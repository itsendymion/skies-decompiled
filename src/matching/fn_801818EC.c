typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ItemUseScreenInputQuery {
    u8 pad_00[4];
    s32 status_04;
    u8 pad_08;
    s8 limit_09;
    u8 pad_0A[6];
    u8 flags_10[0x78];
} ItemUseScreenInputQuery;

typedef struct ItemUseScreenInputFlag {
    s8 value_00;
    u8 pad_01[0x13];
} ItemUseScreenInputFlag;

typedef struct ItemUseScreenInputKind {
    s16 value_00;
    u8 pad_02[0x12];
} ItemUseScreenInputKind;

typedef struct ItemUseScreenInputItem {
    s16 value_00;
    u8 pad_02[0x12];
} ItemUseScreenInputItem;

typedef struct ItemUseScreenInputEntry {
    u8 pad_00[4];
    s32 index_04;
    u8 pad_08[0x0C];
    s32 row_14;
    u8 pad_18[0x2C];
    s32 column_44;
} ItemUseScreenInputEntry;

typedef struct ItemUseScreenInputState {
    u8 pad_00[4];
    s32 cursor_04;
    s32 previous_08;
    u32 mask_0C;
} ItemUseScreenInputState;

typedef struct ItemUseScreenInputActor {
    u8 pad_00[0x24];
    u8 *inner_24;
} ItemUseScreenInputActor;

typedef struct ItemUseScreenInputCategory {
    u8 pad_00[0x12];
    s8 kind_12;
    u8 pad_13[0x11];
} ItemUseScreenInputCategory;

typedef struct ItemUseScreenInputConfig {
    u8 pad_000[0x7C];
    s32 slot_7C;
    u8 pad_080[0xEC];
    s32 mode_16C;
    u8 pad_170[0x1DC];
    s32 page_34C;
    u8 pad_350[0x0C];
    s32 flag_35C;
    u8 pad_360[0x2C];
    s32 value_38C;
} ItemUseScreenInputConfig;

typedef struct ItemUseScreenInputRoot {
    u8 pad_00[0x24];
    ItemUseScreenInputState **state_24;
} ItemUseScreenInputRoot;

extern ItemUseScreenInputConfig menu_page_records;
extern ItemUseScreenInputActor *menu_screen_table[];
extern s8 game_progress[];
extern ItemUseScreenInputRoot *field_menu_root;
extern void *menu_pad_index;
extern ItemUseScreenInputCategory item_records[];
extern const f32 lbl_8034B1C8;
extern const f32 lbl_8034B1CC;

extern ItemUseScreenInputEntry *field_menu_build_current_query(ItemUseScreenInputQuery *query);
extern void field_menu_resolve_resource_slot(s32 slot);
extern s32 menu_input_fires(void *manager, s32 slot);
extern s32 menu_mask_next_enabled(u32 mask, s32 step, s32 value, s32 minimum, s32 maximum);
extern void panel_record_set_animation_state(void *record, s32 field_42, s32 field_48);
extern void inventory_query_run(ItemUseScreenInputQuery *query, s32 selector, s32 value, s32 flags, s32 mode);
extern void item_use_screen_apply_to_target(void);
extern void item_use_screen_reset_selection(void);
extern s32 inventory_query_row_count(s32 selector, s8 row, s32 mode, s8 column);

#define QUERY_FLAGS(query) ((ItemUseScreenInputFlag *)((u8 *)(query) + 0x10))
#define QUERY_KINDS(query) ((ItemUseScreenInputKind *)((u8 *)(query) + 0x14))
#define QUERY_ITEMS(query) ((ItemUseScreenInputItem *)((u8 *)(query) + 0x16))

s32 item_use_screen_input(void)
{
    ItemUseScreenInputQuery query;
    ItemUseScreenInputQuery scan;
    ItemUseScreenInputConfig *config;
    ItemUseScreenInputState *state;
    ItemUseScreenInputEntry *entry;
    ItemUseScreenInputActor **actors;
    s16 item;
    s32 result;
    s32 flag;
    s8 kind;
    s8 selector;
    s8 row;
    s8 column;
    s32 i;
    s32 category;
    s32 slot;

    config = &menu_page_records;
    state = *field_menu_root->state_24;
    entry = field_menu_build_current_query(&query);
    if (QUERY_FLAGS(&query)[entry->index_04].value_00 == 0) {
        field_menu_resolve_resource_slot(3);
        return -1;
    }
    entry = field_menu_build_current_query(&query);
    switch (QUERY_KINDS(&query)[entry->index_04].value_00) {
    case 1:
        if (menu_input_fires(menu_pad_index, 5) != 0) {
            state->previous_08 = state->cursor_04;
            state->cursor_04 = menu_mask_next_enabled(state->mask_0C, 1, state->cursor_04, 0, 7);
            break;
        }
        if (menu_input_fires(menu_pad_index, 4) != 0) {
            state->previous_08 = state->cursor_04;
            state->cursor_04 = menu_mask_next_enabled(state->mask_0C, -1, state->cursor_04, 0, 7);
            break;
        }
        if (menu_input_fires(menu_pad_index, 2) != 0) {
            goto select;
        }
        if (menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_resolve_resource_slot(5);
            return -1;
        }
        goto done;
    case 2:
        if (menu_input_fires(menu_pad_index, 2) != 0) {
            goto select;
        }
        if (menu_input_fires(menu_pad_index, 1) != 0) {
            return -1;
        }
        goto done;
    case 0:
    case 0xF0:
        if (menu_input_fires(menu_pad_index, 2) != 0) {
            goto select;
        }
        if (menu_input_fires(menu_pad_index, 1) != 0) {
            return -1;
        }
        goto done;
    default:
        goto done;
    }
    actors = menu_screen_table + 4;
    panel_record_set_animation_state(actors[state->cursor_04]->inner_24 + 8, 0x15, 0);
    field_menu_resolve_resource_slot(4);
    panel_record_set_animation_state(actors[state->previous_08]->inner_24 + 8, 0x14, 0);
    field_menu_resolve_resource_slot(4);
    goto done;

select:
    entry = field_menu_build_current_query(&query);
    item = QUERY_ITEMS(&query)[entry->index_04].value_00;
    if (menu_page_records.mode_16C == 1) {
        result = 0;
    } else if (menu_page_records.flag_35C == 0) {
        inventory_query_run(&scan, (s8)game_progress[menu_page_records.page_34C + 0x328], menu_page_records.flag_35C,
                    menu_page_records.value_38C, 0);
        category = QUERY_ITEMS(&scan)[menu_page_records.page_34C].value_00 - 0xF0;
        kind = item_records[category].kind_12;
        if (kind < 0x4B) {
            if (kind == 0x35) {
                goto special;
            }
            goto ordinary;
        }
        if (kind < 0x4D) {
            goto special;
        }
        goto ordinary;
    special:
        flag = 1;
        goto map;
    ordinary:
        flag = 0;
    map:
        if (flag != 0) {
            result = 3;
        } else {
            result = 1;
        }
    } else {
        result = 2;
    }
    switch (result) {
    case 2:
        item_use_screen_apply_to_target();
        break;
    case 1:
        item_use_screen_apply_to_target();
        break;
    case 0:
        item_use_screen_apply_to_target();
        break;
    case 3:
        item_use_screen_apply_to_target();
        break;
    }
    entry = field_menu_build_current_query(&query);
    if (item == QUERY_ITEMS(&query)[entry->index_04].value_00) {
        goto done;
    }
    row = entry->row_14;
    column = entry->column_44;
    item_use_screen_reset_selection();
    entry = field_menu_build_current_query(&query);
    selector = game_progress[config->slot_7C + 0x328];
    inventory_query_run(&query, selector, row, column, 0);
    if (query.status_04 != -1) {
        entry->row_14 = row;
        if (query.limit_09 > column) {
            entry->column_44 = column;
            if (inventory_query_row_count(selector, entry->row_14, 0, entry->column_44) <= entry->index_04) {
                entry->index_04 = entry->index_04 - 1;
            }
        }
    }
    actors = menu_screen_table + 4;
    for (i = 0; i < 6; i++) {
        *(f32 *)(actors[0x34 + i]->inner_24 + 0x74) = lbl_8034B1C8;
    }
    slot = entry->row_14 + 0x34;
    *(f32 *)(actors[slot]->inner_24 + 0x74) += lbl_8034B1CC;
    *(f32 *)(actors[slot]->inner_24 + 0x74) += lbl_8034B1CC;
    return -1;

done:
    return 0;
}
