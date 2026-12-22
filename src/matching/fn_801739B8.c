typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct SearchSlotScreenStepRecord {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} SearchSlotScreenStepRecord;

extern u8 menu_screen_table[];
extern u32 field_menu_screen;
extern void *menu_pad_index;
extern u8 *field_menu_sprites2;
extern u8 *field_menu_root;

extern const f32 lbl_8034AE48;
extern const f32 lbl_8034AE4C;
extern const f32 lbl_8034AE50;
extern const f32 lbl_8034AE54;
extern const f32 lbl_8034AE58;
extern const f32 lbl_8034AE5C;
extern const f32 lbl_8034AE60;
extern const f32 lbl_8034AE64;
extern const f32 lbl_8034AE68;
extern const f32 lbl_8034AE6C;
extern const f32 lbl_8034AE70;

extern void field_menu_release_node_boxes_and_modes(void);
extern s32 field_menu_list_node_87_or_88(void);
extern s32 field_menu_list_node_8d_or_8f(void);
extern s32 field_menu_two_state_mode_word(void);
extern s32 field_menu_list_mode_is_1(void);
extern void search_slot_screen_place_windows(void);
extern void search_slot_screen_reset(void);
extern s32 search_slot_screen_step_navigation(void);
extern void panel_record_start_two_axis(void *record, s32 duration, s32 mode, f32 first, f32 second);
extern void panel_record_set_animation_state(void *record, s32 field_42, s32 field_48);
extern void menu_record_set_five_flags(u32 *flags, s8 arg1, s8 arg2, s8 arg3, s8 arg4, s8 arg5);
extern s32 field_menu_any_node_box_busy(void);
extern s32 menu_input_fires(void *table, s32 value);
extern void field_menu_release_node_boxes(void);
extern void *sprite_file_find_group(void *table, s32 index);
extern void field_sprite_group_queue(const void *source, s32 value, f32 first, f32 second, f32 third);
extern s32 field_menu_format_list_selection(char *name);
extern s32 named_route_start_load(const char *name, s8 index);
extern s32 named_route_load(s32 index);
extern void field_menu_select_screen_record(s32 value);

static inline void fn_801739B8_open(void)
{
    u8 **nodes;
    u8 *record;
    s32 index;

    field_menu_release_node_boxes_and_modes();
    index = field_menu_list_node_87_or_88();
    nodes = (u8 **)(menu_screen_table + 0x10);
    *(u32 *)(*(u8 **)(nodes[index] + 0x24)) = 1;
    *(f32 *)(*(u8 **)(nodes[index] + 0x24) + 0x74) = lbl_8034AE48;
    *(u32 *)(*(u8 **)(nodes[field_menu_list_node_8d_or_8f()] + 0x24)) = 1;
    *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x1AC) + 0x24)) = 0;
    search_slot_screen_place_windows();
    record = *(u8 **)(nodes[field_menu_list_node_8d_or_8f()] + 0x24) + 8;
    panel_record_start_two_axis(record, 6, 4, lbl_8034AE4C, lbl_8034AE50);
    panel_record_set_animation_state(record, 0xF, 0);
}

static inline void fn_801739B8_setup(void)
{
    u32 *flags;
    s32 color;
    s32 mask;

    fn_801739B8_open();
    flags = *(u32 **)(*(u8 **)(field_menu_root + 0x24));
    switch (field_menu_two_state_mode_word()) {
    case 0:
        color = 0x3F;
        mask = 0xF;
        break;
    case 1:
        color = 0xFF;
        mask = 0x7FF;
        break;
    }
    flags[3] = color;
    flags[0x13] = mask;
    menu_record_set_five_flags(flags, 1, 0, 0, 0, 1);
    flags[0x1B] = 6;
}

s32 search_slot_screen_step(void)
{
    u8 *global = menu_screen_table;
    u8 **nodes;
    u8 *record;
    u8 *position;
    u8 *menu;
    s32 result;
    SearchSlotScreenStepRecord *sprite;
    s32 index;
    char name[0x30];

    switch (*(u32 *)(global + 0x334)) {
    case 0:
        fn_801739B8_open();
        search_slot_screen_reset();
        *(u32 *)(global + 0x334) = 2;
        break;
    case 1:
        fn_801739B8_setup();
        *(u32 *)(global + 0x334) = 2;
        break;
    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(global + 0x334) = 3;
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(global + 0x334) = 3;
        }
        break;
    case 3:
        result = search_slot_screen_step_navigation();
        menu = menu_screen_table;
        position = *(u8 **)(*(u8 **)(menu_screen_table + 0x10 + field_menu_list_node_8d_or_8f() * 4) + 0x24) + 8;
        sprite = sprite_file_find_group(field_menu_sprites2, 0x44);
        sprite->x_14 = lbl_8034AE54 + *(f32 *)(position + 0x4);
        sprite->y_18 = lbl_8034AE58 + *(f32 *)(position + 0x8);
        field_sprite_group_queue(sprite, 0, lbl_8034AE5C, lbl_8034AE60, *(f32 *)(menu + 0x350));
        sprite = sprite_file_find_group(field_menu_sprites2, 0x43);
        sprite->x_14 = lbl_8034AE64 + *(f32 *)(position + 0x4);
        sprite->y_18 = lbl_8034AE58 + *(f32 *)(position + 0x8);
        field_sprite_group_queue(sprite, 0, lbl_8034AE5C, lbl_8034AE60, *(f32 *)(menu + 0x350));
        switch (result) {
        case -1:
            *(u32 *)(global + 0x334) = 0x18;
            break;
        case 1:
            *(u32 *)(global + 0x334) = 0xC;
            break;
        }
        break;
    case 0xC:
        record = *(u8 **)(*(u8 **)(menu_screen_table + 0x10 + field_menu_list_node_8d_or_8f() * 4) + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 5, lbl_8034AE68, lbl_8034AE50);
        panel_record_set_animation_state(record, 0xF, 0);
        *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x1AC) + 0x24)) = 0;
        field_menu_format_list_selection(name);
        named_route_start_load(name, field_menu_list_mode_is_1());
        *(u32 *)(global + 0x334) = 0x12;
        break;
    case 0x12:
        if (field_menu_any_node_box_busy() == 0 && field_menu_list_mode_is_1() == named_route_load(field_menu_list_mode_is_1())) {
            *(u32 *)(menu_screen_table + 0x338) = 0;
            field_menu_screen = 0x11;
            field_menu_select_screen_record(0x11);
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
        }
        break;
    case 0x18:
        index = field_menu_list_node_87_or_88();
        nodes = (u8 **)(menu_screen_table + 0x10);
        record = *(u8 **)(nodes[index] + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 5, lbl_8034AE6C, lbl_8034AE70);
        panel_record_set_animation_state(record, 0xF, 0);
        record = *(u8 **)(nodes[field_menu_list_node_8d_or_8f()] + 0x24) + 8;
        panel_record_start_two_axis(record, 6, -1, lbl_8034AE68, lbl_8034AE50);
        panel_record_set_animation_state(record, 0xF, 0);
        *(u32 *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x1AC) + 0x24)) = 0;
        *(u32 *)(global + 0x334) = 0x13;
        break;
    case 0x13:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(menu_screen_table + 0x330) = 1;
            field_menu_screen = 0xF;
            field_menu_select_screen_record(0xF);
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(menu_screen_table + 0x330) = 1;
            field_menu_screen = 0xF;
            field_menu_select_screen_record(0xF);
        }
        break;
    }
    return 0;
}
