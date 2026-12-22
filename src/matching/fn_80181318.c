typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ItemUseScreenRunSlot {
    s8 flag_00;
    u8 pad_01[3];
    s16 kind_04;
    s16 item_06;
    u8 pad_08[8];
    void *handle_10;
} ItemUseScreenRunSlot;

typedef struct ItemUseScreenRunQuery {
    u8 pad_00[0x10];
    ItemUseScreenRunSlot slots_10[6];
} ItemUseScreenRunQuery;

typedef struct ItemUseScreenRunRow {
    u8 pad_00[4];
    s32 value_04;
    u8 pad_08[0xC];
    s32 flag_14;
    u8 pad_18[0x2C];
    s32 value_44;
    u8 pad_48[0x30];
} ItemUseScreenRunRow;

typedef struct ItemUseScreenRunCategory {
    u8 pad_00[0x12];
    s8 kind_12;
    u8 pad_13[0x11];
} ItemUseScreenRunCategory;

typedef struct ItemUseScreenRunRecord {
    u8 pad_00[4];
    s32 status_04;
    u8 pad_08[0xC];
    s32 field_14;
    u8 pad_18[0x2C];
    s32 field_44;
} ItemUseScreenRunRecord;

typedef struct ItemUseScreenRunHolder {
    u8 pad_00[0x24];
    u8 *payload_24;
} ItemUseScreenRunHolder;

typedef struct ItemUseScreenRunGlobal {
    u8 pad_00[0xC];
    s8 count_0C;
    u8 pad_0D[3];
    ItemUseScreenRunHolder *entries_10[0x4];
    ItemUseScreenRunHolder *task_20;
    u8 pad_24[0x240];
    ItemUseScreenRunHolder *left_264;
    ItemUseScreenRunHolder *right_268;
    u8 pad_26C[0x88];
    u32 flags_2F4[6];
    s32 state_30C;
} ItemUseScreenRunGlobal;

typedef struct ItemUseScreenRunOwner {
    u8 pad_00[0x24];
    ItemUseScreenRunRecord **slot_24;
} ItemUseScreenRunOwner;

extern ItemUseScreenRunRow menu_page_records[];
extern ItemUseScreenRunGlobal menu_screen_table;
extern ItemUseScreenRunOwner *field_menu_root;
extern void *menu_pad_index;
extern s32 field_menu_screen;
extern s8 game_progress[];
extern ItemUseScreenRunCategory item_records[];
extern void *item_category4_help_texts[];
extern const f32 lbl_8034B1B8;

extern void inventory_query_run(ItemUseScreenRunQuery *query, s32 selector, s32 value, s32 flags, s32 mode);
extern void field_menu_set_help_text(void *value);
extern void item_use_screen_setup_target_selection(void);
extern s32 field_menu_ship_target_available(void);
extern void item_use_screen_place_targets(void);
extern void item_use_screen_slide_targets_in(void);
extern s32 field_menu_any_node_box_busy(void);
extern void field_menu_release_node_boxes(void);
extern s32 menu_input_fires(void *manager, s32 slot);
extern s32 item_use_screen_input(void);
extern void item_use_screen_slide_targets_out(void);
extern void field_menu_select_screen_record(s32 count);
extern void panel_record_start_two_axis(void *record, s32 duration, s32 field_48, f32 x, f32 y);
extern void panel_record_set_animation_state(void *record, u16 field_42, u16 field_48);

static inline s32 fn_80181318_select(void) {
    ItemUseScreenRunQuery scan;
    ItemUseScreenRunRow *config;
    s32 result;
    s32 flag;
    s8 kind;
    s32 category;

    config = menu_page_records;
    if (config[3].value_04 == 1) {
        result = 0;
    } else if (config[7].flag_14 == 0) {
        inventory_query_run(&scan, (s8)game_progress[config[7].value_04 + 0x328], config[7].flag_14,
                    config[7].value_44, 0);
        category = scan.slots_10[config[7].value_04].item_06 - 0xF0;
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
    return result;
}

static inline void fn_80181318_show(void) {
    s32 i;

    for (i = 0; i < menu_screen_table.count_0C; i++) {
        *(u32 *)menu_screen_table.entries_10[i]->payload_24 = 1;
    }
}

static inline void fn_80181318_slide(void) {
    s32 i;
    u8 *ui_record;

    for (i = 0; i < menu_screen_table.count_0C; i++) {
        ui_record = menu_screen_table.entries_10[i]->payload_24 + 8;
        panel_record_start_two_axis(ui_record, 6, 4, lbl_8034B1B8, (f32)(61 + i * 64));
        panel_record_set_animation_state(ui_record, 10, i);
    }
}

s32 item_use_screen_run(void) {
    ItemUseScreenRunQuery query;
    ItemUseScreenRunRow *config;
    s32 count;
    ItemUseScreenRunRow *row;
    ItemUseScreenRunRecord *record;
    s32 mode;
    s32 result;

    config = menu_page_records;
    mode = config[3].value_04;
    switch (mode) {
    case 0:
        count = 7;
        break;
    case 1:
        count = 5;
        break;
    case 2:
        count = 10;
        break;
    case 3:
        count = 8;
        break;
    default:
        count = 7;
        break;
    }
    row = &menu_page_records[count];
    record = field_menu_root->slot_24[0];
    if (mode == 1) {
        inventory_query_run(&query, (s8)game_progress[config[1].value_04 + 0x328], record->field_14,
                    record->field_44, 1);
        if (record->status_04 == 4) {
            field_menu_set_help_text(item_category4_help_texts[query.slots_10[row->value_04].item_06]);
        } else {
            field_menu_set_help_text(query.slots_10[row->value_04].handle_10);
        }
    }
    switch (menu_screen_table.state_30C) {
    case 0:
        item_use_screen_setup_target_selection();
        fn_80181318_show();
        if (field_menu_ship_target_available() != 0) {
            *(u32 *)menu_screen_table.task_20->payload_24 = 1;
        }
        result = fn_80181318_select();
        switch (result) {
        case 3:
            *(u32 *)menu_screen_table.left_264->payload_24 = 1;
            *(u32 *)menu_screen_table.right_268->payload_24 = 1;
            break;
        }
        item_use_screen_place_targets();
        item_use_screen_slide_targets_in();
        menu_screen_table.state_30C = 2;
        break;
    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            menu_screen_table.state_30C = 3;
        } else if (menu_input_fires(menu_pad_index, 2) != 0 || menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            menu_screen_table.state_30C = 3;
        }
        break;
    case 3:
        switch (item_use_screen_input()) {
        case -1:
            menu_screen_table.state_30C = 0x18;
            break;
        case 1:
            menu_screen_table.state_30C = 0xC;
            break;
        }
        break;
    case 0xC:
        item_use_screen_slide_targets_out();
        menu_screen_table.state_30C = 0x12;
        break;
    case 0x12:
        field_menu_any_node_box_busy();
        break;
    case 0x18:
        item_use_screen_slide_targets_out();
        result = fn_80181318_select();
        switch (result) {
        case 3:
            fn_80181318_slide();
            break;
        }
        menu_screen_table.state_30C = 0x13;
        break;
    case 0x13:
        if (field_menu_any_node_box_busy() == 0) {
            switch (config[3].value_04) {
            case 0:
                count = 7;
                break;
            case 1:
                count = 5;
                break;
            case 2:
                count = 10;
                break;
            case 3:
                count = 8;
                break;
            }
            field_menu_screen = count;
            menu_screen_table.flags_2F4[count] = 1;
            field_menu_select_screen_record(count);
        } else if (menu_input_fires(menu_pad_index, 2) != 0 || menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            switch (config[3].value_04) {
            case 0:
                count = 7;
                break;
            case 1:
                count = 5;
                break;
            case 2:
                count = 10;
                break;
            case 3:
                count = 8;
                break;
            }
            field_menu_screen = count;
            menu_screen_table.flags_2F4[count] = 1;
            field_menu_select_screen_record(count);
        }
        break;
    }
    return 0;
}
