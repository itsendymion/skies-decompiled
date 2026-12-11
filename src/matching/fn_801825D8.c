typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct ItemUseScreenSlideTargetsInRow {
    u8 pad_00[4];
    s16 kind;
    s16 value;
    u8 pad_08[12];
} ItemUseScreenSlideTargetsInRow;

typedef struct ItemUseScreenSlideTargetsInQuery {
    u8 header[16];
    ItemUseScreenSlideTargetsInRow rows[6];
} ItemUseScreenSlideTargetsInQuery;

typedef struct ItemUseScreenSlideTargetsInItem {
    s16 value;
    u8 pad[0x12];
} ItemUseScreenSlideTargetsInItem;

typedef struct ItemUseScreenSlideTargetsInCategory {
    u8 pad[0x12];
    s8 value;
    u8 tail[0x11];
} ItemUseScreenSlideTargetsInCategory;

extern u8 *field_menu_root;
extern void *field_menu_build_current_query(ItemUseScreenSlideTargetsInQuery *);
extern u8 menu_screen_table[];
extern u8 menu_page_records[];
extern u8 game_progress[];
extern ItemUseScreenSlideTargetsInCategory item_records[];
extern const float lbl_8034B1DC;
extern const float lbl_8034B1D0;
extern const float lbl_8034B1D4;
extern const float lbl_8034B1E0;

extern void inventory_query_run(ItemUseScreenSlideTargetsInQuery *entry, s8 selector, int value,
                        int flags, int mode);
extern int field_menu_ship_target_available(void);
extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42, u16 field_48);

void item_use_screen_slide_targets_in(void)
{
    ItemUseScreenSlideTargetsInQuery selected;
    ItemUseScreenSlideTargetsInQuery entry;
    u8 *selection;
    u8 *query_record;
    int mode;
    s8 value;
    int category_index;
    int i;
    u8 *record;
    float position;

    selection = **(u8 ***)(field_menu_root + 0x24);

    if (*(int *)(menu_page_records + 0x16C) == 1) {
        mode = 0;
        goto dispatch;
    } else {
        if (*(int *)(menu_page_records + 0x35C) != 0) {
            goto mode_2;
        } else {
            s16 item_value;

            inventory_query_run(
                &entry,
                (s8)game_progress[*(int *)(menu_page_records + 0x34C) + 0x328],
                *(int *)(menu_page_records + 0x35C),
                *(int *)(menu_page_records + 0x38C), 0);
            item_value =
                ((ItemUseScreenSlideTargetsInItem *)((u8 *)&entry + 0x16))
                    [*(int *)(menu_page_records + 0x34C)]
                        .value;
            category_index = item_value - 0xF0;
            value = item_records[category_index].value;
            if (value < 75) {
                if (value == 53) {
                    goto special_value;
                }
                goto ordinary_value;
            }
            if (value < 77) {
                goto special_value;
            }
            goto ordinary_value;

special_value:
            mode = 1;
            goto map_mode;
ordinary_value:
            mode = 0;
map_mode:
            if (mode == 0) {
                goto map_to_one;
            }
            mode = 3;
            goto dispatch;
map_to_one:
            mode = 1;
            goto dispatch;
        }
    }

mode_2:
    mode = 2;

dispatch:
    switch (mode) {
    case 0:
    {
        for (i = 0; i < (s8)menu_screen_table[0x0C]; i++) {
            record = *(u8 **)(*(u8 **)(menu_screen_table + 0x10 + i * 4) +
                                  0x24) + 8;
            position = (float)(i * 0x40 + 0x3D);
            panel_record_start_two_axis(record, 6, 4, lbl_8034B1DC, position);
            query_record = field_menu_build_current_query(&selected);
            switch (selected.rows[*(int *)(query_record + 4)].kind) {
            case 1:
                if (*(int *)(selection + 4) == i) {
                    panel_record_set_animation_state(record, 10, i);
                } else {
                    panel_record_set_animation_state(record, 15, i + 1);
                }
                break;
            case 2:
                panel_record_set_animation_state(record, 10, i);
                break;
            }
        }
        if (field_menu_ship_target_available() != 0) {
            record = *(u8 **)(*(u8 **)(menu_screen_table + 0x20) + 0x24) + 8;
            panel_record_start_two_axis(record, 6, 4, lbl_8034B1DC, lbl_8034B1D0);
            query_record = field_menu_build_current_query(&selected);
            switch (selected.rows[*(int *)(query_record + 4)].kind) {
            case 1:
                if (*(int *)(selection + 4) == 4) {
                    panel_record_set_animation_state(record, 10, 4);
                } else {
                    panel_record_set_animation_state(record, 15, 5);
                }
                break;
            case 2:
                break;
            }
        }
        break;
    }
    case 1:
    {
        for (i = 0; i < (s8)menu_screen_table[0x0C]; i++) {
            record = *(u8 **)(*(u8 **)(menu_screen_table + 0x10 + i * 4) +
                                  0x24) + 8;
            position = (float)(i * 0x40 + 0x3D);
            panel_record_start_two_axis(record, 6, 4, lbl_8034B1DC, position);
            query_record = field_menu_build_current_query(&selected);
            switch (selected.rows[*(int *)(query_record + 4)].kind) {
            case 1:
                if (*(int *)(selection + 4) == i) {
                    panel_record_set_animation_state(record, 10, i);
                } else {
                    panel_record_set_animation_state(record, 15, i + 1);
                }
                break;
            case 2:
                panel_record_set_animation_state(record, 10, i);
                break;
            }
        }
        break;
    }
    case 2:
        if (field_menu_ship_target_available() != 0) {
            record = *(u8 **)(*(u8 **)(menu_screen_table + 0x20) + 0x24) + 8;
            panel_record_start_two_axis(record, 6, 4, lbl_8034B1DC, lbl_8034B1D0);
            panel_record_set_animation_state(record, 10, 4);
        }
        break;
    case 3:
        record = *(u8 **)(*(u8 **)(menu_screen_table + 0x264) + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 4, lbl_8034B1DC, lbl_8034B1D4);
        panel_record_set_animation_state(record, 10, 0);
        record = *(u8 **)(*(u8 **)(menu_screen_table + 0x268) + 0x24) + 8;
        panel_record_start_two_axis(record, 6, 4, lbl_8034B1E0, lbl_8034B1D4);
        panel_record_set_animation_state(record, 10, 0);
        break;
    }
}
