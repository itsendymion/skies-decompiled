typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;

typedef struct TwoTabListInputTable {
    u8 pad_00[0x18];
    s16 first_18[5];
    s16 second_22[3];
} TwoTabListInputTable;

typedef struct TwoTabListInputGlobal {
    u8 pad_00[4];
    TwoTabListInputTable *table;
    u8 pad_08[8];
    u8 *entries[0x100];
} TwoTabListInputGlobal;

extern TwoTabListInputGlobal menu_screen_table;
extern u8 menu_page_records[];
extern u8 *field_menu_root;
extern void *menu_pad_index;

extern const float lbl_8034B0C0;
extern const float lbl_8034B0C4;
extern const float lbl_8034B0C8;

extern void *item_description_text(s16 value);
extern void field_menu_set_help_text(void *value);
extern int menu_input_fires(void *value, int mode);
extern u32 menu_mask_next_enabled(u32 mask, int direction, int current, int unused,
                      int limit);
extern void field_menu_resolve_resource_slot(int value);
extern void panel_record_finish_animation(void *record);
extern void panel_record_set_animation_state(void *record, s16 field_42, s16 field_48);
extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_reset_to_lower(void *record);

/*
 * Menu page input handler: publishes the description for the selected row,
 * then polls the pad (priority 5, 4, 7, 6, 2, 1).  Up/down (5/4) moves the
 * row within the tab and re-animates the new and previous rows; right/left
 * (7/6) switches the tab, records it in the config block, slides the new
 * tab's rows in and the old tab's rows out, and resets the selection.
 * Button 2 returns 1 after field_menu_resolve_resource_slot(2); button 1 returns -1.
 */
int two_tab_list_input(void)
{
    int j; /* second loop index: its own web, ranked first */
    u8 *config;
    TwoTabListInputTable *table;
    void *record;
    int value;
    int base;
    int count;
    u8 *state;
    int i;
    int index;

    table = menu_screen_table.table;
    config = menu_page_records;
    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    switch (*(int *)(state + 0x24)) {
    case 0:
        value = table->first_18[*(int *)(state + 4)];
        break;
    case 1:
        value = table->second_22[*(int *)(state + 4)];
        break;
    }
    if (value != -1) {
        field_menu_set_help_text(item_description_text((s16)value));
    } else {
        field_menu_set_help_text(0);
    }

    if (menu_input_fires(menu_pad_index, 5)) {
        *(int *)(state + 8) = *(int *)(state + 4);
        *(int *)(state + 4) = menu_mask_next_enabled(*(u32 *)(state + 0xC), 1, *(int *)(state + 4), 0, 7);
        goto row_changed;
    } else if (menu_input_fires(menu_pad_index, 4)) {
        *(int *)(state + 8) = *(int *)(state + 4);
        *(int *)(state + 4) = menu_mask_next_enabled(*(u32 *)(state + 0xC), -1, *(int *)(state + 4), 0, 7);
        goto row_changed;
    } else if (menu_input_fires(menu_pad_index, 7)) {
        *(int *)(state + 0x28) = *(int *)(state + 0x24);
        *(int *)(state + 0x24) = menu_mask_next_enabled(*(u32 *)(state + 0x2C), 1, *(int *)(state + 0x24), 0, 7);
        *(int *)(config + 0x208) = *(int *)(state + 0x28);
        *(int *)(config + 0x204) = *(int *)(state + 0x24);
        goto tab_changed;
    } else if (menu_input_fires(menu_pad_index, 6)) {
        *(int *)(state + 0x28) = *(int *)(state + 0x24);
        *(int *)(state + 0x24) = menu_mask_next_enabled(*(u32 *)(state + 0x2C), -1, *(int *)(state + 0x24), 0, 7);
        *(int *)(config + 0x208) = *(int *)(state + 0x28);
        *(int *)(config + 0x204) = *(int *)(state + 0x24);
        goto tab_changed;
    } else if (menu_input_fires(menu_pad_index, 2)) {
        field_menu_resolve_resource_slot(2);
        return 1;
    } else if (menu_input_fires(menu_pad_index, 1)) {
        return -1;
    }
    goto done;

row_changed:
    switch (*(int *)(state + 0x24)) {
    case 0:
        base = 0x7A;
        break;
    case 1:
        base = 0x7F;
        break;
    }
    record = *(u8 **)(menu_screen_table.entries[base + *(int *)(state + 4)] + 0x24) + 8;
    panel_record_finish_animation(record);
    panel_record_set_animation_state(record, 0x15, 0);
    field_menu_resolve_resource_slot(4);
    record = *(u8 **)(menu_screen_table.entries[base + *(int *)(state + 8)] + 0x24) + 8;
    panel_record_finish_animation(record);
    panel_record_set_animation_state(record, 0x14, 0);
    goto done;

tab_changed:
    switch (*(int *)(state + 0x24)) {
    case 0:
        count = 5;
        base = 0x7A;
        break;
    case 1:
        count = 3;
        base = 0x7F;
        break;
    }
    for (i = 0; i < count; i++) {
        /* retail keeps the index live and recomputes the element address
           for the trailing update instead of reusing the first one */
        index = base + i;
        record = *(u8 **)(menu_screen_table.entries[index] + 0x24) + 8;
        panel_record_finish_animation(record);
        panel_record_start_two_axis(record, 6, -1, lbl_8034B0C0, (float)(i * 0x40 + 0x3D));
        panel_record_reset_to_lower(record);
        if (i == 0) {
            panel_record_set_animation_state(record, 0xA, 0);
        } else {
            panel_record_set_animation_state(record, 0xF, 0);
        }
        *(float *)(*(u8 **)(menu_screen_table.entries[base + i] + 0x24) + 0x74) += lbl_8034B0C4;
    }

    switch (*(int *)(state + 0x28)) {
    case 0:
        *(int *)(state + 0xC) = 7;
        count = 5;
        base = 0x7A;
        break;
    case 1:
        *(int *)(state + 0xC) = 0x1F;
        count = 3;
        base = 0x7F;
        break;
    }
    for (j = 0; j < count; j++) {
        index = base + j;
        record = *(u8 **)(menu_screen_table.entries[index] + 0x24) + 8;
        panel_record_finish_animation(record);
        panel_record_start_two_axis(record, 6, -1, lbl_8034B0C8, (float)(j * 0x40 + 0x3D));
        if (j == *(int *)(state + 4)) {
            panel_record_set_animation_state(record, 5, 0);
        } else {
            panel_record_set_animation_state(record, 0xF, 0);
        }
        *(float *)(*(u8 **)(menu_screen_table.entries[base + j] + 0x24) + 0x74) -= lbl_8034B0C4;
    }
    *(int *)(state + 4) = 0;
    *(int *)(state + 8) = 0;
    field_menu_resolve_resource_slot(4);

done:
    return 0;
}
