typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ItemPlacementRunSelectionSearch {
    s32 row_00;
    s32 column_04;
    s32 direction_08;
    s32 mode_0C;
    s32 result_index_10;
    s32 found_14;
} ItemPlacementRunSelectionSearch;

typedef struct ItemPlacementRunSelectionRecord {
    u8 pad_00[0x24];
    f32 x_24;
    f32 y_28;
} ItemPlacementRunSelectionRecord;

typedef struct ItemPlacementRunSelectionPayload {
    u8 pad_00[0x08];
    ItemPlacementRunSelectionRecord record_08;
} ItemPlacementRunSelectionPayload;

typedef struct ItemPlacementRunSelectionNode {
    u8 pad_00[0x24];
    ItemPlacementRunSelectionPayload *payload_24;
} ItemPlacementRunSelectionNode;

typedef struct ItemPlacementRunSelectionSlot {
    u8 pad_00[4];
    s32 column_04;
    u8 pad_08[0x3C];
    s32 row_44;
    u8 pad_48[0x30];
} ItemPlacementRunSelectionSlot;

typedef struct ItemPlacementRunSelectionState {
    u8 pad_00[0x6C];
    s32 mode_6C;
} ItemPlacementRunSelectionState;

typedef struct ItemPlacementRunSelectionOwner {
    u8 pad_00[0x24];
    ItemPlacementRunSelectionState **records_24;
} ItemPlacementRunSelectionOwner;

typedef struct ItemPlacementRunSelectionSprite {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} ItemPlacementRunSelectionSprite;

extern u8 menu_screen_table[];
extern ItemPlacementRunSelectionSlot menu_page_records[];
extern ItemPlacementRunSelectionSearch placement_search;
extern ItemPlacementRunSelectionOwner *field_menu_root;
extern void *menu_pad_index;
extern void *field_menu_sprites2;
extern const f32 lbl_8034AFDC;
extern const f32 lbl_8034AFE0;
extern const f32 lbl_8034AFE4;
extern const f32 lbl_8034AFE8;
extern const f32 lbl_8034AFEC;
extern const f32 lbl_8034AFF0;
extern const f32 lbl_8034AFF4;
extern const f32 lbl_8034AFF8;

extern s32 field_menu_list_mode_const_10(void);
extern s32 field_menu_list_mode_is_1(void);
extern s32 field_menu_list_node_8e_or_90(void);
extern s32 field_menu_list_has_two_found(void);
extern ItemPlacementRunSelectionSprite *sprite_file_find_group(void *table, s32 index);
extern void field_sprite_group_queue(ItemPlacementRunSelectionSprite *sprite, s32 value, f32 first, f32 second, f32 third);
extern s32 menu_input_fires(void *manager, s32 slot);
extern void field_menu_list_step_to_found(ItemPlacementRunSelectionSearch *search);
extern void field_menu_grid_cell_count(ItemPlacementRunSelectionSearch *search);
extern void field_menu_resolve_resource_slot(s32 slot);
extern s32 field_menu_any_node_box_busy(void);
extern void field_menu_release_node_boxes(void);
extern void named_route_unload(s32 index);
extern s32 field_menu_format_model_name(u8 *buffer, s32 value);
extern s32 named_route_start_load(u8 *name, s8 index);
extern s32 named_route_load(s32 index);
extern void panel_record_start_two_axis(void *record, s32 first, s32 second, f32 x, f32 y);
extern void panel_record_set_animation_state(void *record, s32 field_42, s32 field_48);

#define NODES ((ItemPlacementRunSelectionNode **)(menu_screen_table + 0x10))

/* Commits the saved search into the current slot and names its item. */
static inline void fn_80179BA4_commit(ItemPlacementRunSelectionSlot *slot)
{
    u8 name[0x20];

    named_route_unload(field_menu_list_mode_is_1());
    slot->row_44 = placement_search.row_00;
    slot->column_04 = placement_search.column_04;
    field_menu_format_model_name(name, placement_search.result_index_10);
    named_route_start_load(name, field_menu_list_mode_is_1());
}

static inline void fn_80179BA4_search(ItemPlacementRunSelectionSearch *search, ItemPlacementRunSelectionSlot *slot, s32 direction)
{
    search->row_00 = slot->row_44;
    search->column_04 = slot->column_04;
    search->direction_08 = direction;
    search->result_index_10 = -1;
    search->mode_0C = field_menu_list_mode_is_1();
    search->found_14 = 0;
    switch (search->mode_0C) {
    case 0:
        field_menu_list_step_to_found(search);
        break;
    case 1:
        field_menu_grid_cell_count(search);
        break;
    }
}

s32 item_placement_run_selection(void)
{
    ItemPlacementRunSelectionSearch search;
    ItemPlacementRunSelectionState *state;
    ItemPlacementRunSelectionRecord *entry;
    u8 *global;
    ItemPlacementRunSelectionSlot *current;
    ItemPlacementRunSelectionSlot *slot;
    ItemPlacementRunSelectionRecord *record;
    ItemPlacementRunSelectionSprite *sprite;

    state = *field_menu_root->records_24;
    slot = &menu_page_records[field_menu_list_mode_const_10()];
    switch (state->mode_6C) {
    case 6:
        if (field_menu_list_has_two_found() != 0) {
            global = menu_screen_table;
            entry = &NODES[field_menu_list_node_8e_or_90()]->payload_24->record_08;
            sprite = sprite_file_find_group(field_menu_sprites2, 0x45);
            sprite->x_14 = lbl_8034AFE8 + entry->x_24;
            sprite->y_18 = lbl_8034AFEC + entry->y_28;
            field_sprite_group_queue(sprite, 0, lbl_8034AFF0, lbl_8034AFF4, *(f32 *)(global + 0x350));
            sprite = sprite_file_find_group(field_menu_sprites2, 0x46);
            sprite->x_14 = lbl_8034AFF8 + entry->x_24;
            sprite->y_18 = lbl_8034AFEC + entry->y_28;
            field_sprite_group_queue(sprite, 0, lbl_8034AFF0, lbl_8034AFF4, *(f32 *)(global + 0x350));
        }
        if (menu_input_fires(menu_pad_index, 0x10) != 0) {
            fn_80179BA4_search(&search, slot, 1);
        } else if (menu_input_fires(menu_pad_index, 0x11) != 0) {
            fn_80179BA4_search(&search, slot, -1);
        } else if (menu_input_fires(menu_pad_index, 2) != 0) {
            field_menu_resolve_resource_slot(2);
            return 1;
        } else if (menu_input_fires(menu_pad_index, 1) != 0) {
            return -1;
        } else {
            goto done;
        }
        break;
    case 3:
        if (field_menu_any_node_box_busy() == 0) {
            state->mode_6C = 4;
            current = &menu_page_records[field_menu_list_mode_const_10()];
            fn_80179BA4_commit(current);
        } else if (menu_input_fires(menu_pad_index, 0x11) != 0 || menu_input_fires(menu_pad_index, 0x10) != 0) {
            field_menu_release_node_boxes();
            current = &menu_page_records[field_menu_list_mode_const_10()];
            fn_80179BA4_commit(current);
            state->mode_6C = 4;
        }
        goto done;
    case 4:
        if (field_menu_list_mode_is_1() == named_route_load(field_menu_list_mode_is_1())) {
            record = &NODES[field_menu_list_node_8e_or_90()]->payload_24->record_08;
            panel_record_start_two_axis(record, 6, 4, lbl_8034AFE4, lbl_8034AFE0);
            panel_record_set_animation_state(record, 0xF, 0);
            state->mode_6C = 5;
        }
        goto done;
    case 5:
        if (field_menu_any_node_box_busy() == 0) {
            state->mode_6C = 6;
        } else if (menu_input_fires(menu_pad_index, 0x11) != 0 || menu_input_fires(menu_pad_index, 0x10) != 0) {
            field_menu_release_node_boxes();
            state->mode_6C = 6;
        }
        goto done;
    default:
        goto done;
    }
    if (search.found_14 == 1) {
        record = &NODES[field_menu_list_node_8e_or_90()]->payload_24->record_08;
        panel_record_start_two_axis(record, 6, 4, lbl_8034AFDC, lbl_8034AFE0);
        panel_record_set_animation_state(record, 0xF, 1);
        state->mode_6C = 3;
        placement_search.row_00 = search.row_00;
        placement_search.column_04 = search.column_04;
        placement_search.direction_08 = search.direction_08;
        placement_search.result_index_10 = search.result_index_10;
        placement_search.mode_0C = search.mode_0C;
        placement_search.found_14 = search.found_14;
    }
done:
    return 0;
}
