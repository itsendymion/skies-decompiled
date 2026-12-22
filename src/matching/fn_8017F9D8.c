typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct MoonberryScreenInputPayload {
    s32 flag_00;
    u8 pad_04[4];
    u8 record_08[0xB4];
    void *text_BC;
} MoonberryScreenInputPayload;

typedef struct MoonberryScreenInputNode {
    u8 pad_00[0x24];
    MoonberryScreenInputPayload *payload_24;
} MoonberryScreenInputNode;

typedef struct MoonberryScreenInputOwner {
    u8 pad_00[0x24];
    u8 *holder_24;
} MoonberryScreenInputOwner;

typedef struct MoonberryScreenInputState {
    u8 pad_00[4];
    s32 slot_04;
    s32 previous_08;
    u8 pad_0C[8];
    s32 field_14;
    s32 field_18;
    u8 pad_1C[8];
    s32 index_24;
    s32 previous_index_28;
    u32 mask_2C;
    u8 pad_30[0x3C];
    s32 mode_6C;
} MoonberryScreenInputState;

typedef struct MoonberryScreenInputConfig {
    u8 pad_00[0x7C];
    s32 index_7C;
} MoonberryScreenInputConfig;

typedef struct MoonberryScreenInputRow {
    s8 present_00;
    u8 pad_01[0x0F];
    s32 value_10;
} MoonberryScreenInputRow;

typedef struct MoonberryScreenInputEntry {
    u8 pad_00[0x0B];
    s8 field_0B;
    s32 field_0C;
    MoonberryScreenInputRow rows_10[6];
} MoonberryScreenInputEntry;

typedef struct MoonberryScreenInputText {
    const char *label_00;
    s32 value_04;
    const char *caption_08;
    s32 field_0C;
    u8 pad_10[4];
    u8 flag_14;
} MoonberryScreenInputText;

typedef struct MoonberryScreenInputTable {
    u8 pad_00[0x10];
    MoonberryScreenInputNode *nodes_10[0xA0];
} MoonberryScreenInputTable;

typedef struct MoonberryScreenInputKind {
    u8 pad_00[0x16];
    s16 stock_16;
    u8 pad_18[0x44];
} MoonberryScreenInputKind;

extern MoonberryScreenInputTable menu_screen_table;
extern MoonberryScreenInputConfig menu_page_records;
extern MoonberryScreenInputKind game_progress[];
extern MoonberryScreenInputOwner *field_menu_root;
extern void *menu_pad_index;

extern void inventory_query_run(MoonberryScreenInputEntry *entry, int kind, s32 arg2, s32 arg3, s32 mode);
extern void field_menu_set_help_text(s32 value);
extern s32 menu_input_fires(void *manager, s32 slot);
extern s32 menu_mask_next_enabled(u32 mask, s32 step, s32 value, s32 minimum, s32 maximum);
extern void *field_menu_resolve_resource_slot(s32 slot);
extern void moonberry_screen_step_count_slide(s32 flag);
extern void moonberry_screen_run_exchange_slide(void);
extern void moonberry_remove(s32 value);
extern s8 moonberry_owned_count(void);
extern void party_member_learn_super_moves(s32 kind);
extern void panel_record_reset_to_lower(void *record);
extern void panel_record_set_animation_state(s16 *record, s16 arg1, s16 arg2);

/* Matching-only emission-order aid: the translation-unit string pool
 * `lbl_802E9640` orders "Moonberries", "Moonberries Left", "Berries Needed";
 * this accessor is dropped by the function selector. */
static const char *fn_8017F9D8_pool(s32 index)
{
    if (index == 0) {
        return "Moonberries";
    }
    if (index == 1) {
        return "Moonberries Left";
    }
    return "Berries Needed";
}

static inline void add_stock(MoonberryScreenInputKind *item, s32 count)
{
    item->stock_16 += count;
}

static inline MoonberryScreenInputState *menu_state(void)
{
    return *(MoonberryScreenInputState **)field_menu_root->holder_24;
}

s32 moonberry_screen_input(void)
{
    MoonberryScreenInputEntry entry;
    MoonberryScreenInputEntry current;
    MoonberryScreenInputEntry check;
    MoonberryScreenInputEntry price;
    MoonberryScreenInputEntry sold;
    MoonberryScreenInputEntry bought;
    MoonberryScreenInputTable *table;
    s32 count;
    u8 *selectors;
    s32 kind;
    MoonberryScreenInputState *state;
    s32 index;
    MoonberryScreenInputState *current_state;

    state = *(MoonberryScreenInputState **)field_menu_root->holder_24;
    selectors = (u8 *)game_progress + 0x328;
    kind = *(s8 *)&selectors[menu_page_records.index_7C];
    inventory_query_run(&entry, kind, 0, 0, 2);
    for (count = 0; count < 6; count++) {
        if (entry.rows_10[count].present_00 == 0) {
            break;
        }
    }

    table = &menu_screen_table;
    table->nodes_10[0x64]->payload_24->flag_00 = 1;
    current_state = menu_state();
    inventory_query_run(&current, (s8)selectors[menu_page_records.index_7C], 0, 0, 2);
    field_menu_set_help_text(current.rows_10[current_state->slot_04].value_10);

    switch (state->mode_6C) {
    case 6:
        table->nodes_10[0x64]->payload_24->flag_00 = 0;
        moonberry_screen_run_exchange_slide();
        goto done;
    case 3:
        moonberry_screen_step_count_slide(0);
        goto done;
    case 4:
        moonberry_screen_step_count_slide(1);
        goto done;
    case 5:
        if (menu_input_fires(menu_pad_index, 2) != 0) {
            state->mode_6C = 4;
            if (state->field_14 != 0) {
                field_menu_resolve_resource_slot(5);
                goto done;
            }
            goto buy;
        }
        if (menu_input_fires(menu_pad_index, 1) != 0) {
            state->mode_6C = 4;
            goto done;
        }
        if (menu_input_fires(menu_pad_index, 4) != 0) {
            if (state->field_14 == 0) {
                goto done;
            }
            state->field_14 = 0;
            state->field_18 = 1;
            goto toggle;
        }
        if (menu_input_fires(menu_pad_index, 5) != 0) {
            if (state->field_14 == 1) {
                goto done;
            }
            state->field_14 = 1;
            state->field_18 = 0;
            goto toggle;
        }
        goto done;
    default:
        goto handle_input;
    }

handle_input:
    if (menu_input_fires(menu_pad_index, 5) != 0) {
        state->previous_08 = state->slot_04;
        state->slot_04++;
        if (state->slot_04 >= count) {
            state->slot_04 = 0;
        }
        goto update_first;
    }

    if (menu_input_fires(menu_pad_index, 4) != 0) {
        state->previous_08 = state->slot_04;
        state->slot_04--;
        if (state->slot_04 < 0) {
            state->slot_04 = count - 1;
            if (state->slot_04 < 0) {
                state->slot_04 = 0;
            }
        }
        goto update_first;
    }

    if (menu_input_fires(menu_pad_index, 0x10) != 0) {
        state->previous_index_28 = state->index_24;
        state->index_24 = menu_mask_next_enabled(state->mask_2C, 1, state->index_24, 0, 7);
        goto complete;
    }

    if (menu_input_fires(menu_pad_index, 0x11) != 0) {
        state->previous_index_28 = state->index_24;
        state->index_24 = menu_mask_next_enabled(state->mask_2C, -1, state->index_24, 0, 7);
        goto complete;
    }

    if (menu_input_fires(menu_pad_index, 2) != 0) {
        inventory_query_run(&check, (s8)selectors[menu_page_records.index_7C], 0, 0, 2);
        if (state->slot_04 == check.field_0C) {
            s32 have;

            inventory_query_run(&price, (s8)selectors[menu_page_records.index_7C], 0, 0, 2);
            have = price.field_0B;
            if (have <= moonberry_owned_count()) {
                state->mode_6C = 3;
                {
                    MoonberryScreenInputEntry needed;
                    MoonberryScreenInputText *text;

                    text = menu_screen_table.nodes_10[0x6A]->payload_24->text_BC;
                    text->label_00 = "Moonberries";
                    text->caption_08 = "Berries Needed";
                    text->value_04 = moonberry_owned_count();
                    inventory_query_run(&needed, (s8)selectors[menu_page_records.index_7C], 0, 0, 2);
                    text->field_0C = needed.field_0B;
                    text->flag_14 = 0;
                }
                {
                    MoonberryScreenInputEntry left;
                    MoonberryScreenInputText *text;
                    s32 left_count;

                    text = menu_screen_table.nodes_10[0x6B]->payload_24->text_BC;
                    text->label_00 = "Moonberries Left";
                    text->caption_08 = 0;
                    inventory_query_run(&left, (s8)selectors[menu_page_records.index_7C], 0, 0, 2);
                    left_count = left.field_0B;
                    text->value_04 = moonberry_owned_count() - left_count;
                    text->field_0C = -1;
                    text->flag_14 = 1;
                }

                state = menu_state();
                state->field_14 = 0;
                state->field_18 = 1;
                panel_record_reset_to_lower(menu_screen_table.nodes_10[0x9B]->payload_24->record_08);
                panel_record_reset_to_lower(menu_screen_table.nodes_10[0x9C]->payload_24->record_08);
                field_menu_resolve_resource_slot(2);
            } else {
                field_menu_resolve_resource_slot(3);
            }
        } else {
            field_menu_resolve_resource_slot(3);
        }
        goto done;
    }

    if (menu_input_fires(menu_pad_index, 1) != 0) {
        return -1;
    }
    goto done;

update_first:
    if (state->previous_08 == state->slot_04) {
        goto done;
    }
    field_menu_resolve_resource_slot(0);
    goto done;

buy:
    {
        MoonberryScreenInputEntry needed;
        MoonberryScreenInputText *text;

        inventory_query_run(&sold, (s8)selectors[menu_page_records.index_7C], 0, 0, 2);
        moonberry_remove((s8)sold.field_0B);
        inventory_query_run(&bought, (s8)selectors[menu_page_records.index_7C], 0, 0, 2);
        add_stock(&game_progress[kind], bought.field_0B);
        text = menu_screen_table.nodes_10[0x6A]->payload_24->text_BC;
        text->label_00 = "Moonberries";
        text->caption_08 = "Berries Needed";
        text->value_04 = moonberry_owned_count();
        inventory_query_run(&needed, (s8)selectors[menu_page_records.index_7C], 0, 0, 2);
        text->field_0C = needed.field_0B;
        text->flag_14 = 0;
        party_member_learn_super_moves(kind);
        field_menu_resolve_resource_slot(0x17);
    }
    goto done;

toggle:
    {
        s16 *ui_record;

        index = state->field_14 + 0x9B;
        ui_record = (s16 *)menu_screen_table.nodes_10[index]->payload_24->record_08;
        panel_record_set_animation_state(ui_record, 0x15, 0);
        field_menu_resolve_resource_slot(4);
        index = state->field_18 + 0x9B;
        ui_record = (s16 *)menu_screen_table.nodes_10[index]->payload_24->record_08;
        panel_record_set_animation_state(ui_record, 0x14, 0);
    }
    goto done;

complete:
    state->mode_6C = 6;

done:
    return 0;
}
