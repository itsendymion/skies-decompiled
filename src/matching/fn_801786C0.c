typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct CommandColumnRunSelectionPayload {
    u32 field_00;
    u8 pad_04[0x70];
    float field_74;
} CommandColumnRunSelectionPayload;

typedef struct CommandColumnRunSelectionNode {
    u8 pad_00[0x24];
    CommandColumnRunSelectionPayload *payload_24;
} CommandColumnRunSelectionNode;

typedef struct CommandColumnRunSelectionGlobal {
    u8 pad_00[0x10];
    CommandColumnRunSelectionNode *entries[0x67];
} CommandColumnRunSelectionGlobal;

typedef struct CommandColumnRunSelectionConfig {
    u8 pad_00[0x7C];
    int index_7C;
} CommandColumnRunSelectionConfig;

typedef struct CommandColumnRunSelectionState {
    u32 flags_00;
    int field_04;
    int field_08;
    u8 pad_0C[8];
    int field_14;
    int field_18;
    u32 field_1C;
    u8 pad_20[4];
    u32 field_24;
    int field_28;
    u32 field_2C;
    u8 pad_30[0x14];
    int field_44;
    u8 pad_48[0x24];
    int field_6C;
} CommandColumnRunSelectionState;

typedef struct CommandColumnRunSelectionOwner {
    u8 pad_00[0x24];
    CommandColumnRunSelectionState **slot_24;
} CommandColumnRunSelectionOwner;

typedef struct CommandColumnRunSelectionResult {
    u8 pad_00[0x10];
    void *value_10;
} CommandColumnRunSelectionResult;

typedef struct CommandColumnRunSelectionQuery {
    int field_00;
    int field_04;
    u8 field_08;
    u8 pad_09[7];
    CommandColumnRunSelectionResult results[6];
} CommandColumnRunSelectionQuery;

extern CommandColumnRunSelectionGlobal menu_screen_table;
extern CommandColumnRunSelectionConfig menu_page_records;
extern CommandColumnRunSelectionOwner *field_menu_root;
extern u8 game_progress[];
extern void *menu_pad_index;
extern const float lbl_8034AFB0;

extern int inventory_query_row_count(s8 arg0, s8 arg1, int mode, s8 arg3);
extern void menu_record_set_five_flags(u32 *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4,
                        s8 arg5);
extern void inventory_query_run(void *entry, s8 arg1, int arg2, int arg3, int mode);
extern void field_menu_set_help_text(void *value);
extern int command_column_run_page_switch(void);
extern int menu_input_fires(void *manager, int slot);
extern int menu_mask_next_enabled(u32 mask, int step, int value, int minimum, int maximum);
extern int field_menu_refresh_query(void *entry);
extern void *field_menu_resolve_resource_slot(int slot);

int command_column_run_selection(void)
{
    CommandColumnRunSelectionQuery query;
    CommandColumnRunSelectionState *state;
    int count;

    state = field_menu_root->slot_24[0];
    count = inventory_query_row_count(
        (s8)game_progress[menu_page_records.index_7C + 0x328],
        (s8)state->field_14, 1, (s8)state->field_44);

    menu_screen_table.entries[0x62]->payload_24->field_00 = 1;
    menu_record_set_five_flags(&state->flags_00, 1, 1, 0, 0, 0);

    inventory_query_run(
        &query,
        (s8)game_progress[menu_page_records.index_7C + 0x328],
        state->field_14,
        state->field_44,
        1);
    field_menu_set_help_text(query.results[state->field_04].value_10);

    switch (state->field_6C) {
    case 6:
        menu_screen_table.entries[0x62]->payload_24->field_00 = 0;
        command_column_run_page_switch();
        state->field_04 = 0;
        goto done;
    default:
        goto handle_input;
    }

handle_input:
    if (menu_input_fires(menu_pad_index, 5) != 0) {
        state->field_08 = state->field_04;
        state->field_04++;
        if (state->field_04 >= count) {
            state->field_04 = 0;
        }
        goto update_first;
    }

    if (menu_input_fires(menu_pad_index, 4) != 0) {
        state->field_08 = state->field_04;
        state->field_04--;
        if (state->field_04 < 0) {
            state->field_04 = count - 1;
        }
        goto update_first;
    }

    if (menu_input_fires(menu_pad_index, 7) != 0) {
        state->field_18 = state->field_14;
        state->field_14 = menu_mask_next_enabled(state->field_1C, 1, state->field_14,
                                      0, 7);
        goto update_second;
    }

    if (menu_input_fires(menu_pad_index, 6) != 0) {
        state->field_18 = state->field_14;
        state->field_14 = menu_mask_next_enabled(state->field_1C, -1, state->field_14,
                                      0, 7);
        goto update_second;
    }

    if (menu_input_fires(menu_pad_index, 0x10) != 0) {
        state->field_28 = state->field_24;
        state->field_24 = menu_mask_next_enabled(state->field_2C, 1, state->field_24,
                                      0, 7);
        goto complete;
    }

    if (menu_input_fires(menu_pad_index, 0x11) != 0) {
        state->field_28 = state->field_24;
        state->field_24 = menu_mask_next_enabled(state->field_2C, -1, state->field_24,
                                      0, 7);
        goto complete;
    }

    if (menu_input_fires(menu_pad_index, 2) != 0) {
        if (field_menu_refresh_query(&query) == 1) {
            field_menu_resolve_resource_slot(2);
            return 1;
        }
        field_menu_resolve_resource_slot(3);
        goto done;
    }

    if (menu_input_fires(menu_pad_index, 1) != 0) {
        field_menu_resolve_resource_slot(5);
        return -1;
    }
    goto done;

update_first:
    if (state->field_08 == state->field_04) {
        goto done;
    }
    field_menu_resolve_resource_slot(0);
    goto done;

update_second:
    if (state->field_18 == state->field_14) {
        goto done;
    }
    field_menu_resolve_resource_slot(0);
    state->field_04 = 0;
    state->field_08 = 0;
    {
        int index;

        index = state->field_18 + 0x3B;
        menu_screen_table.entries[index]->payload_24->field_74 -=
            lbl_8034AFB0;
        menu_screen_table.entries[index]->payload_24->field_74 -=
            lbl_8034AFB0;
        index = state->field_14 + 0x3B;
        menu_screen_table.entries[index]->payload_24->field_74 +=
            lbl_8034AFB0;
        menu_screen_table.entries[index]->payload_24->field_74 +=
            lbl_8034AFB0;
    }
    goto done;

complete:
    state->field_6C = 6;

done:
    return 0;
}
