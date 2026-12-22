typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

extern u8 menu_screen_table[];
extern u8 *field_menu_root;
extern u32 field_menu_screen;
extern void *menu_pad_index;
extern void *field_menu_sprites2;
extern const f32 lbl_8034ADE0;
extern const f32 lbl_8034ADE4;
extern const f32 lbl_8034ADE8;
extern const f32 lbl_8034ADEC;
extern const f32 lbl_8034ADF0;
extern const f32 lbl_8034ADF4;

extern void field_menu_release_node_boxes_and_modes(void);
extern void field_menu_set_help_text(void *value);
extern void card_screen_place_shared_windows(void);
extern void card_screen_start_sibling_transitions(void);
extern void card_screen_open_list_page(void);
extern int field_menu_any_node_box_busy(void);
extern int menu_input_fires(void *manager, int value);
extern void field_menu_release_node_boxes(void);
extern int card_screen_input_step(void);
extern void *sprite_file_find_group(void *table, int index);
extern void field_sprite_group_queue(const void *source, int value, f32 first, f32 second, f32 third);
extern void crew_snapshot_duty_states(s8 *flags);
extern void flag_425_set(int slot);
extern void flag_425_clear(int slot);
extern void field_menu_recompute_ship_stats(void);
extern void card_screen_fill_skill_table(void);
extern void card_screen_start_resource_transitions(void);
extern void field_menu_select_screen_record(int value);

/* Places markers 0x45/0x46 beside the 0x224 node. Its entry data block starts
   8 bytes into the payload, as in selection_screen_place_effect_pair/fn_80177134/fn_8017BBC8. */
static inline void fn_80171C80_place_markers(void)
{
    u8 *base = menu_screen_table;
    u8 *record = *(u8 **)(*(u8 **)(base + 0x224) + 0x24) + 8;
    u8 *resource;

    resource = sprite_file_find_group(field_menu_sprites2, 0x45);
    *(f32 *)(resource + 0x14) = lbl_8034ADE4 + *(f32 *)(record + 0x4);
    *(f32 *)(resource + 0x18) = lbl_8034ADE8 + *(f32 *)(record + 0x8);
    field_sprite_group_queue(resource, 0, lbl_8034ADEC, lbl_8034ADF0, *(f32 *)(base + 0x350));

    resource = sprite_file_find_group(field_menu_sprites2, 0x46);
    *(f32 *)(resource + 0x14) = lbl_8034ADF4 + *(f32 *)(record + 0x4);
    *(f32 *)(resource + 0x18) = lbl_8034ADE8 + *(f32 *)(record + 0x8);
    field_sprite_group_queue(resource, 0, lbl_8034ADEC, lbl_8034ADF0, *(f32 *)(base + 0x350));
}

int card_screen_state_step(void)
{
    u8 *global = menu_screen_table;

    switch (*(u32 *)(global + 0x32C)) {
    case 0:
        field_menu_release_node_boxes_and_modes();
        *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x7C) + 0x24)) = 1;
        *(f32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x7C) + 0x24) + 0x74) = lbl_8034ADE0;
        *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x20) + 0x24)) = 1;
        *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x1E8) + 0x24)) = 1;
        *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x1EC) + 0x24)) = 1;
        *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x21C) + 0x24)) = 1;
        *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x224) + 0x24)) = 1;
        *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x220) + 0x24)) = 1;
        *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x228) + 0x24)) = 1;
        *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x190) + 0x24)) = 1;
        field_menu_set_help_text(0);
        card_screen_place_shared_windows();
        card_screen_start_sibling_transitions();
        card_screen_open_list_page();
        *(u32 *)(global + 0x32C) = 2;
        break;
    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(global + 0x32C) = 3;
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(global + 0x32C) = 3;
        }
        break;
    case 3: {
        int result;

        result = card_screen_input_step();
        fn_80171C80_place_markers();
        switch (result) {
        case -1:
            *(u32 *)(global + 0x32C) = 0x18;
            break;
        case 1:
            *(u32 *)(global + 0x32C) = 0x0C;
            break;
        }
        break;
    }
    case 12: {
        u8 *state;
        s8 flags[0x18];
        int slot;

        fn_80171C80_place_markers();
        state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));
        crew_snapshot_duty_states(flags);
        slot = *(int *)(state + 0x44) * 2;
        if (flags[slot] != -1) {
            if (flags[slot] == 0) {
                if (flags[slot + 1] == 1) {
                    flag_425_set(slot);
                    flag_425_clear(*(int *)(state + 0x44) * 2 + 1);
                }
            } else if (flags[slot + 1] == 0) {
                flag_425_clear(slot);
                flag_425_set(*(int *)(state + 0x44) * 2 + 1);
            }
        }
        field_menu_recompute_ship_stats();
        card_screen_fill_skill_table();
        *(u32 *)(global + 0x32C) = 3;
        break;
    }
    case 18:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(menu_screen_table + 0x2FC) = 0;
            field_menu_screen = 2;
            field_menu_select_screen_record(2);
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(menu_screen_table + 0x2FC) = 0;
            field_menu_screen = 2;
            field_menu_select_screen_record(2);
        }
        break;
    case 24:
        card_screen_start_resource_transitions();
        *(u32 *)(global + 0x32C) = 0x13;
        break;
    case 19:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(menu_screen_table + 0x328) = 0;
            field_menu_screen = 0x0D;
            field_menu_select_screen_record(0x0D);
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(menu_screen_table + 0x328) = 0;
            field_menu_screen = 0x0D;
            field_menu_select_screen_record(0x0D);
        }
        break;
    }

    return 0;
}
