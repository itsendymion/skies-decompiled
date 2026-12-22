typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct QueryEntry {
    u8 bytes[0x88];
} QueryEntry;

extern u8 menu_screen_table[];
extern u8 menu_page_records[];
extern u8 game_progress[];
extern u8 *field_menu_root;
typedef struct QueryResource {
    void *value;
    u8 pad[0x10];
} QueryResource;
typedef struct QueryItem {
    s16 value;
    u8 pad[0x12];
} QueryItem;
typedef struct ItemCategory {
    u8 pad[0x12];
    s8 value;
    u8 tail[0x11];
} ItemCategory;
extern ItemCategory item_records[];
extern void *item_category4_help_texts[];

extern u8 *field_menu_build_current_query(QueryEntry *entry);
extern void inventory_query_run(QueryEntry *entry, s8 arg1, int arg2, int arg3, int mode);
extern int field_menu_ship_target_available(void);
extern void field_menu_set_help_text(void *value);
extern void menu_record_set_five_flags(u32 *flags, s8 arg1, s8 arg2, s8 arg3, s8 arg4, s8 arg5);

void item_use_screen_setup_target_selection(void)
{
    QueryEntry query2;
    QueryEntry query;
    u8 *config_entry;
    u8 *config;
    int result;
    int i;
    u32 mask;
    u8 *state;
    s16 value;
    s8 kind;
    int category_index;

    config = menu_page_records;
    config_entry = field_menu_build_current_query(&query2);
    state = *(u8 **)(*(u8 **)(field_menu_root + 0x24));

    if (*(int *)(menu_page_records + 0x16C) == 1) {
        result = 0;
        goto dispatch;
    } else {
        if (*(int *)(menu_page_records + 0x35C) != 0) {
            goto result_2;
        } else {
            s16 item_value;

            inventory_query_run(
                &query, (s8)game_progress[*(int *)(menu_page_records + 0x34C) + 0x328],
                *(int *)(menu_page_records + 0x35C), *(int *)(menu_page_records + 0x38C), 0);
            item_value =
                ((QueryItem *)((u8 *)&query + 0x16))[*(int *)(menu_page_records + 0x34C)]
                    .value;
            category_index = item_value - 0xF0;
            kind = item_records[category_index].value;
            if (kind < 75) {
                if (kind == 53) {
                    goto special_value;
                }
                goto ordinary_value;
            }
            if (kind < 77) {
                goto special_value;
            }
            goto ordinary_value;

        special_value:
            result = 1;
            goto map_result;
        ordinary_value:
            result = 0;
        map_result:
            if (result == 0) {
                goto map_to_one;
            }
            result = 3;
            goto dispatch;
        map_to_one:
            result = 1;
            goto dispatch;
        }
    }

result_2:
    result = 2;

dispatch:
    switch (result) {
    case 0:
        mask = 0;
        for (i = 0; i < *(s8 *)(menu_screen_table + 0x0C); i++) {
            mask |= 1u << i;
        }
        if (field_menu_ship_target_available() != 0) {
            mask |= 0x10;
        }
        *(u32 *)(state + 0x0C) = mask;
        *(u32 *)(state + 0x04) = 0;
        inventory_query_run(&query2, (s8)game_progress[*(int *)(config + 0x7C) + 0x328],
                    *(int *)(state + 0x14), *(int *)(state + 0x44), 1);
        if (*(int *)(state + 0x04) == 4) {
            value =
                ((QueryItem *)((u8 *)&query2 + 0x16))[*(int *)(config_entry + 4)].value;
            field_menu_set_help_text(item_category4_help_texts[value]);
        } else {
            field_menu_set_help_text(
                ((QueryResource *)((u8 *)&query2 + 0x20))[*(int *)(config_entry + 4)]
                    .value);
        }
        break;
    case 1:
        mask = 0;
        for (i = 0; i < *(s8 *)(menu_screen_table + 0x0C); i++) {
            mask |= 1u << i;
        }
        *(u32 *)(state + 0x0C) = mask;
        *(u32 *)(state + 0x04) = 0;
        break;
    case 2:
        *(u32 *)(state + 0x0C) = 0x10;
        *(u32 *)(state + 0x04) = 4;
        break;
    case 3:
        *(u32 *)(state + 0x0C) = 1;
        *(u32 *)(state + 0x04) = 0;
        break;
    }

    menu_record_set_five_flags((u32 *)state, 1, 0, 0, 0, 0);
}
