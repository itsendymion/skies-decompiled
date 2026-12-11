typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

typedef struct ItemUseScreenPlaceTargetsQuery {
    u8 bytes[0x88];
} ItemUseScreenPlaceTargetsQuery;

typedef struct ItemUseScreenPlaceTargetsItem {
    s16 value;
    u8 pad[0x12];
} ItemUseScreenPlaceTargetsItem;

typedef struct ItemUseScreenPlaceTargetsCategory {
    u8 pad[0x12];
    s8 value;
    u8 tail[0x11];
} ItemUseScreenPlaceTargetsCategory;

extern u8 menu_screen_table[];
extern u8 menu_page_records[];
extern u8 game_progress[];
extern ItemUseScreenPlaceTargetsCategory item_records[];
extern const float lbl_8034B1B8;
extern const float lbl_8034B1D0;
extern const float lbl_8034B1D4;
extern const float lbl_8034B1D8;

extern void inventory_query_run(ItemUseScreenPlaceTargetsQuery *entry, s8 selector, int value,
                        int flags, int mode);
extern int field_menu_ship_target_available(void);
extern void panel_record_set_target(float *record, float first, float second);
extern void panel_record_set_position(float *record, float first, float second);
extern void panel_record_reset_to_lower(void *record);

void item_use_screen_place_targets(void)
{
    ItemUseScreenPlaceTargetsQuery entry;
    int mode;
    s8 value;
    int category_index;
    int i;
    float *record;
    float position;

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
                ((ItemUseScreenPlaceTargetsItem *)((u8 *)&entry + 0x16))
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
            record = (float *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x10 + i * 4) +
                                         0x24) + 8);
            position = (float)(i * 0x40 + 0x3D);
            panel_record_reset_to_lower(record);
            panel_record_set_target(record, lbl_8034B1B8, position);
            panel_record_set_position(record, lbl_8034B1B8, position);
        }
        if (field_menu_ship_target_available() != 0) {
            record = (float *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x20) + 0x24) + 8);
            panel_record_reset_to_lower(record);
            panel_record_set_target(record, lbl_8034B1B8, lbl_8034B1D0);
            panel_record_set_position(record, lbl_8034B1B8, lbl_8034B1D0);
        }
        break;
    }
    case 1:
    {
        for (i = 0; i < (s8)menu_screen_table[0x0C]; i++) {
            record = (float *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x10 + i * 4) +
                                         0x24) + 8);
            position = (float)(i * 0x40 + 0x3D);
            panel_record_reset_to_lower(record);
            panel_record_set_target(record, lbl_8034B1B8, position);
            panel_record_set_position(record, lbl_8034B1B8, position);
        }
        break;
    }
    case 2:
        if (field_menu_ship_target_available() != 0) {
            record = (float *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x20) + 0x24) + 8);
            panel_record_reset_to_lower(record);
            panel_record_set_target(record, lbl_8034B1B8, lbl_8034B1D0);
            panel_record_set_position(record, lbl_8034B1B8, lbl_8034B1D0);
        }
        break;
    case 3:
        record = (float *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x264) + 0x24) + 8);
        panel_record_reset_to_lower(record);
        panel_record_set_target(record, lbl_8034B1B8, lbl_8034B1D4);
        panel_record_set_position(record, lbl_8034B1B8, lbl_8034B1D4);
        record = (float *)(*(u8 **)(*(u8 **)(menu_screen_table + 0x268) + 0x24) + 8);
        panel_record_reset_to_lower(record);
        panel_record_set_target(record, lbl_8034B1D8, lbl_8034B1D4);
        panel_record_set_position(record, lbl_8034B1D8, lbl_8034B1D4);
        break;
    }
}
