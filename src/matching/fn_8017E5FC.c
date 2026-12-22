typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct TransitionScreenInputPayload {
    u8 pad_00[8];
    u8 record_08[0x6C];
    f32 offset_74;
} TransitionScreenInputPayload;

typedef struct TransitionScreenInputNode {
    u8 pad_00[0x24];
    TransitionScreenInputPayload *payload_24;
} TransitionScreenInputNode;

typedef struct TransitionScreenInputTable {
    u8 pad_00[0x10];
    TransitionScreenInputNode *nodes_10[0xA0];
} TransitionScreenInputTable;

typedef struct TransitionScreenInputState {
    u8 pad_00[4];
    s32 cursor_04;
    s32 previous_08;
    void *list_0C;
    u8 pad_10[0x14];
    s32 page_24;
    s32 previous_page_28;
    void *page_list_2C;
    u8 pad_30[0x3C];
    s32 mode_6C;
} TransitionScreenInputState;

extern TransitionScreenInputTable menu_screen_table;
extern u8 *field_menu_root;
extern void *menu_pad_index;
extern const f32 lbl_8034B120;
extern const f32 lbl_8034B124;
extern const f32 lbl_8034B128;

extern s32 menu_input_fires(void *table, s32 value);
extern s32 menu_mask_next_enabled(void *list, s32 step, s32 index, s32 arg3, s32 arg4);
extern void field_menu_resolve_resource_slot(s32 sound);
extern void panel_record_finish_animation(void *record);
extern void panel_record_reset_to_upper(void *record);
extern void panel_record_start_two_axis(void *record, s32 duration, s32 mode, f32 first, f32 second);
extern void panel_record_set_animation_state(void *record, s32 field_42, s32 field_48);

static inline void fn_8017E5FC_select(TransitionScreenInputState *state)
{
    s32 slot = state->cursor_04 + 0x78;
    TransitionScreenInputNode **nodes = menu_screen_table.nodes_10;

    panel_record_set_animation_state(nodes[slot]->payload_24->record_08, 0x15, 0);
    field_menu_resolve_resource_slot(4);
    slot = state->previous_08 + 0x78;
    panel_record_set_animation_state(nodes[slot]->payload_24->record_08, 0x14, 0);
}

static inline void fn_8017E5FC_hide_page(s32 page)
{
    s32 i;
    TransitionScreenInputNode **node;
    u8 *record;

    switch (page) {
    case 0:
        for (i = 0; i < 5; i++) {
            node = &menu_screen_table.nodes_10[0x7A + i];
            record = (*node)->payload_24->record_08;
            panel_record_finish_animation(record);
            panel_record_start_two_axis(record, 6, -1, lbl_8034B128, (f32)((i + 1) * 0x40 + 0x3D));
            panel_record_set_animation_state(record, 10, 0);
            (*node)->payload_24->offset_74 -= lbl_8034B124;
        }
        break;
    case 1:
        for (i = 0; i < 3; i++) {
            node = &menu_screen_table.nodes_10[0x7F + i];
            record = (*node)->payload_24->record_08;
            panel_record_finish_animation(record);
            panel_record_start_two_axis(record, 6, -1, lbl_8034B128, (f32)((i + 1) * 0x40 + 0x3D));
            panel_record_set_animation_state(record, 10, 0);
            (*node)->payload_24->offset_74 -= lbl_8034B124;
        }
        break;
    }
}

s32 transition_screen_input(void)
{
    TransitionScreenInputState *state = *(TransitionScreenInputState **)(*(u8 **)(field_menu_root + 0x24));

    if (state->mode_6C == 6) {
        goto done;
    }
    if (menu_input_fires(menu_pad_index, 5) != 0) {
        state->previous_08 = state->cursor_04;
        state->cursor_04 = menu_mask_next_enabled(state->list_0C, 1, state->cursor_04, 0, 7);
        if (state->cursor_04 != state->previous_08) {
            goto changed;
        }
        goto done;
    }
    if (menu_input_fires(menu_pad_index, 4) != 0) {
        state->previous_08 = state->cursor_04;
        state->cursor_04 = menu_mask_next_enabled(state->list_0C, -1, state->cursor_04, 0, 7);
        if (state->cursor_04 != state->previous_08) {
            goto changed;
        }
        goto done;
    }
    if (menu_input_fires(menu_pad_index, 7) != 0) {
        state->previous_page_28 = state->page_24;
        state->page_24 = menu_mask_next_enabled(state->page_list_2C, 1, state->page_24, 0, 7);
        goto pages;
    }
    if (menu_input_fires(menu_pad_index, 6) != 0) {
        state->previous_page_28 = state->page_24;
        state->page_24 = menu_mask_next_enabled(state->page_list_2C, -1, state->page_24, 0, 7);
        goto pages;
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

changed:
    fn_8017E5FC_select(state);
    goto done;

pages:
    switch (state->page_24) {
    case 0:
        {
            u8 *record;
            TransitionScreenInputNode **node;
            s32 i;

            for (i = 0; i < 5; i++) {
                node = &menu_screen_table.nodes_10[0x7A + i];
                record = (*node)->payload_24->record_08;
                panel_record_finish_animation(record);
                panel_record_reset_to_upper(record);
                panel_record_start_two_axis(record, 6, -1, lbl_8034B120, (f32)((i + 1) * 0x40 + 0x3D));
                panel_record_set_animation_state(record, 5, 0);
                (*node)->payload_24->offset_74 += lbl_8034B124;
            }
        }
        break;
    case 1:
        {
            s32 i;
            u8 *record;
            TransitionScreenInputNode **node;

            for (i = 0; i < 3; i++) {
                node = &menu_screen_table.nodes_10[0x7F + i];
                record = (*node)->payload_24->record_08;
                panel_record_finish_animation(record);
                panel_record_reset_to_upper(record);
                panel_record_start_two_axis(record, 6, -1, lbl_8034B120, (f32)((i + 1) * 0x40 + 0x3D));
                panel_record_set_animation_state(record, 5, 0);
                (*node)->payload_24->offset_74 += lbl_8034B124;
            }
        }
        break;
    }
    fn_8017E5FC_hide_page(state->previous_page_28);
    field_menu_resolve_resource_slot(4);
done:
    return 0;
}
