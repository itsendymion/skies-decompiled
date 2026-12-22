typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SelectionEditorRunTwoModeRecord {
    u32 field_00;
    int field_04;
    int field_08;
    int field_0C;
    int field_10;
    int field_14;
    int field_18;
    int field_1C;
    u8 unknown_20[0x24];
    int field_44;
    int field_48;
    int field_4C;
    u8 unknown_50[0x1C];
    int field_6C;
} SelectionEditorRunTwoModeRecord;

typedef struct SelectionEditorRunTwoModeQueryEntry {
    int field_00;
    int field_04;
    u8 field_08;
    u8 field_09;
    u8 unknown_0A[2];
    void *field_0C;
    s8 field_10;
    u8 unknown_11[3];
} SelectionEditorRunTwoModeQueryEntry;

typedef struct SelectionEditorRunTwoModePayload {
    u32 field_00;
    u8 unknown_04[0x70];
    float field_74;
} SelectionEditorRunTwoModePayload;

typedef struct SelectionEditorRunTwoModeNode {
    u8 unknown_00[0x24];
    SelectionEditorRunTwoModePayload *payload_24;
} SelectionEditorRunTwoModeNode;

typedef struct SelectionEditorRunTwoModeConfig {
    u8 unknown_00[0x7C];
    int offset_7C;
} SelectionEditorRunTwoModeConfig;

typedef struct SelectionEditorRunTwoModeSelectorTable {
    u8 unknown_00[0x328];
    s8 entries[1];
} SelectionEditorRunTwoModeSelectorTable;

typedef struct SelectionEditorRunTwoModeRecordHolder {
    SelectionEditorRunTwoModeRecord *record_00;
} SelectionEditorRunTwoModeRecordHolder;

typedef struct SelectionEditorRunTwoModeOwner {
    u8 unknown_00[0x24];
    SelectionEditorRunTwoModeRecordHolder *holder_24;
} SelectionEditorRunTwoModeOwner;

extern SelectionEditorRunTwoModeNode *menu_screen_table[];
extern u8 menu_page_records[];
extern SelectionEditorRunTwoModeSelectorTable game_progress;
extern u8 *field_menu_root;
extern void *menu_pad_index;

extern int inventory_query_row_count(s8 arg0, s8 arg1, int mode, s8 arg3);
extern int inventory_query_page_count(s8 arg0, s8 arg1, int mode, s8 arg3);
extern void inventory_query_run(SelectionEditorRunTwoModeQueryEntry *entry, s8 selector,
                        int value, int flags, int mode);
extern void field_menu_set_help_text(void *value);
extern int field_menu_refresh_query(SelectionEditorRunTwoModeQueryEntry *entry);
extern void menu_record_set_five_flags(u32 *flags, s8 arg1, s8 arg2, s8 arg3, s8 arg4,
                        s8 arg5);
extern int menu_input_fires(void *manager, int slot);
extern int menu_mask_next_enabled(u32 mask, int step, int value, int minimum,
                       int maximum);
extern void field_menu_resolve_resource_slot(int slot);
extern void inventory_sort_apply_choice(void);

extern const float lbl_8034AF58;

int selection_editor_run_two_mode(void)
{
    const s8 *selectors;
    const u8 *config;
    int selector;
    SelectionEditorRunTwoModeRecord *record;
    int field_04_limit;
    int field_44_limit;
    SelectionEditorRunTwoModeQueryEntry entries[7];

    config = menu_page_records;
    record = *(SelectionEditorRunTwoModeRecord **)(*(u8 **)(field_menu_root + 0x24));
    selectors = game_progress.entries;
    selector = selectors[*(int *)(config + 0x7C)];
    field_04_limit = inventory_query_row_count(
        selector, (s8)record->field_14, 0,
        (s8)record->field_44);
    field_44_limit = inventory_query_page_count(
        selector, (s8)record->field_14, 0,
        (s8)record->field_44);

    if (menu_input_fires(menu_pad_index, 9) != 0) {
        inventory_sort_apply_choice();
        field_menu_resolve_resource_slot(0);
    }

    switch (record->field_6C) {
    case 1:
        inventory_query_run(entries, (s8)selectors[*(int *)(config + 0x7C)],
                    record->field_14,
                    record->field_44, 0);
        field_menu_set_help_text(entries[record->field_04 + 1].field_0C);
        menu_screen_table[0x65]->payload_24->field_00 = 1;
        menu_record_set_five_flags((u32 *)record, 1, 0, 0, 0, 1);

        if (menu_input_fires(menu_pad_index, 5) != 0) {
            record->field_08 = record->field_04;
            record->field_04 += 1;
            if (record->field_04 < field_04_limit) {
                goto compare_field_04;
            }
            menu_screen_table[0x65]->payload_24->field_00 = 0;
            record->field_04 = 0;
            field_menu_resolve_resource_slot(0);
            record->field_6C = 0;
            return 0;
        }

        if (menu_input_fires(menu_pad_index, 4) != 0) {
            record->field_08 = record->field_04;
            record->field_04 -= 1;
            if (record->field_04 >= 0) {
                goto compare_field_04;
            }
            menu_screen_table[0x65]->payload_24->field_00 = 0;
            record->field_04 = field_04_limit - 1;
            field_menu_resolve_resource_slot(0);
            record->field_6C = 0;
            return 0;
        }

        if (menu_input_fires(menu_pad_index, 7) != 0) {
            record->field_48 = record->field_44;
            record->field_44 += 1;
            if (record->field_44 >= field_44_limit) {
                record->field_44 = 0;
            }
            goto compare_field_44;
        }

        if (menu_input_fires(menu_pad_index, 6) != 0) {
            record->field_48 = record->field_44;
            record->field_44 -= 1;
            if (record->field_44 < 0) {
                record->field_44 = field_44_limit - 1;
            }
            goto compare_field_44;
        }

        if (menu_input_fires(menu_pad_index, 2) != 0) {
            if (field_menu_refresh_query(entries) == 1) {
                field_menu_resolve_resource_slot(4);
                return 1;
            }
            field_menu_resolve_resource_slot(3);
            goto return_zero;
        }

        if (menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_resolve_resource_slot(5);
            record->field_6C = 0;
            return 0;
        }
        goto return_zero;

    case 0:
        field_menu_set_help_text(0);
        menu_screen_table[0x65]->payload_24->field_00 = 0;
        record->field_6C = 0;
        menu_record_set_five_flags((u32 *)record, 0, 1, 0, 0, 0);

        if (menu_input_fires(menu_pad_index, 7) != 0) {
            record->field_18 = record->field_14;
            record->field_14 = menu_mask_next_enabled(record->field_1C, 1,
                                           record->field_14, 0, 7);
            goto compare_field_14;
        }

        if (menu_input_fires(menu_pad_index, 6) != 0) {
            record->field_18 = record->field_14;
            record->field_14 = menu_mask_next_enabled(record->field_1C, -1,
                                           record->field_14, 0, 7);
            goto compare_field_14;
        }

        if (menu_input_fires(menu_pad_index, 2) != 0) {
            field_menu_resolve_resource_slot(2);
            record->field_6C = 1;
            return 0;
        }

        if (menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_resolve_resource_slot(5);
            return -1;
        }

        if (menu_input_fires(menu_pad_index, 4) != 0) {
            field_menu_resolve_resource_slot(0);
            record->field_6C = 1;
            record->field_04 = inventory_query_row_count(
                                   (s8)selectors[*(int *)(config + 0x7C)],
                                   (s8)record->field_14, 0,
                                   (s8)record->field_44) - 1;
            return 0;
        }

        if (menu_input_fires(menu_pad_index, 5) != 0) {
            field_menu_resolve_resource_slot(0);
            record->field_6C = 1;
            record->field_04 = 0;
            return 0;
        }
        goto return_zero;

    default:
        goto compare_field_04;
    }

    goto return_zero;

compare_field_04:
    if (record->field_08 != record->field_04) {
        field_menu_resolve_resource_slot(0);
    }
    goto return_zero;

compare_field_44:
    if (record->field_48 != record->field_44) {
        field_menu_resolve_resource_slot(0);
        record->field_04 = 0;
        record->field_08 = 0;
    }
    goto return_zero;

compare_field_14:
    if (record->field_18 != record->field_14) {
        SelectionEditorRunTwoModeNode **table;
        int index;

        field_menu_resolve_resource_slot(0);
        record->field_04 = 0;
        record->field_08 = 0;
        record->field_44 = 0;
        record->field_48 = 0;

        table = menu_screen_table + 4;

        index = record->field_18 + 0x34;
        table[index]
            ->payload_24->field_74 -= lbl_8034AF58;
        table[index]
            ->payload_24->field_74 -= lbl_8034AF58;
        index = record->field_14 + 0x34;
        table[index]
            ->payload_24->field_74 += lbl_8034AF58;
        table[index]
            ->payload_24->field_74 += lbl_8034AF58;
    }
    goto return_zero;

return_zero:
    return 0;
}
