typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ShopItemTransactionMenuVisual {
    u8 pad_00[0x52];
    u16 field_52;
    u8 pad_54[0x02];
    s16 field_56;
} ShopItemTransactionMenuVisual;

typedef struct ShopItemTransactionMenuCursor {
    u8 pad_00[0x14];
    s16 field_14;
    u8 pad_16[0x02];
    u16 page_18;
    u16 row_1a;
    u16 category_1c;
    u8 mode_1e;
} ShopItemTransactionMenuCursor;

typedef struct ShopItemTransactionMenuExtra {
    u8 pad_00[0x0A];
    u16 field_0a;
    u16 field_0c;
} ShopItemTransactionMenuExtra;

typedef struct ShopItemTransactionMenuObject {
    u8 pad_00[0x19];
    u8 field_19;
    u8 pad_1a[0x0A];
    u8 *flag_24;
    ShopItemTransactionMenuVisual *visual_28;
    u8 pad_2c[0x04];
    ShopItemTransactionMenuCursor *cursor_30;
    u8 pad_34[0x04];
    ShopItemTransactionMenuExtra *extra_38;
} ShopItemTransactionMenuObject;

typedef struct ShopItemTransactionMenuState {
    u8 pad_000[0x03];
    u8 mode_03;
    s16 field_04;
    u16 field_06;
    u8 pad_008[0x114];
    u32 field_11c;
    u32 field_120;
    u32 field_124;
    u8 pad_128[0xD8];
    ShopItemTransactionMenuObject *object_200;
    ShopItemTransactionMenuObject *object_204;
    u8 pad_208[0x04];
    ShopItemTransactionMenuObject *object_20c;
    u8 pad_210[0x04];
    ShopItemTransactionMenuObject *object_214;
    ShopItemTransactionMenuObject *object_218;
    ShopItemTransactionMenuObject *object_21c;
} ShopItemTransactionMenuState;

typedef struct ShopItemTransactionMenuItemList {
    u32 count;
    u32 items[0x50];
} ShopItemTransactionMenuItemList;

typedef struct ShopItemTransactionMenuLists {
    ShopItemTransactionMenuItemList lists[5];
} ShopItemTransactionMenuLists;

typedef struct ShopItemTransactionMenuRoot {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1a[0x0A];
    ShopItemTransactionMenuState *state_24;
    u8 pad_28[0x08];
    ShopItemTransactionMenuLists *lists_30;
} ShopItemTransactionMenuRoot;

typedef struct ShopItemTransactionMenuController {
    u8 pad_00[0x08];
    u32 flags_08;
} ShopItemTransactionMenuController;

typedef struct ShopItemTransactionMenuTables {
    u8 pad_000[0x34C];
    s32 bonus_34c;
    u8 pad_350[0x04];
    u32 tables_354[4][0x50];
} ShopItemTransactionMenuTables;

extern ShopItemTransactionMenuRoot *shop_screen_task;
extern ShopItemTransactionMenuController *pad_record_table[];
extern ShopItemTransactionMenuTables game_progress;

extern ShopItemTransactionMenuObject *shop_text_window_create(ShopItemTransactionMenuRoot *root, f32 value);
extern ShopItemTransactionMenuObject *shop_create_item_list_panel(ShopItemTransactionMenuRoot *root);
extern ShopItemTransactionMenuObject *shop_item_detail_panel_create(ShopItemTransactionMenuRoot *root);
extern ShopItemTransactionMenuObject *shop_price_panel_create(ShopItemTransactionMenuRoot *root, u16 selector);
extern void menu_input_repeat_reset(void);
extern void shop_init_entry_table(void);
extern u32 shop_list_sellable_items(u32 *table, u32 *items, u32 count);
extern u32 shop_list_buy_back_items(u32 *items);
extern void panel_record_start_two_axis(ShopItemTransactionMenuVisual *visual, u16 duration, s16 target, f32 x, f32 y);
extern void panel_record_set_animation_state(ShopItemTransactionMenuVisual *visual, u16 duration, u16 selector);
extern void panel_record_start_transition(ShopItemTransactionMenuVisual *visual, u16 duration, s16 target, f32 value);
extern void shop_step_item_category(ShopItemTransactionMenuRoot *root, u32 direction);
extern s32 shop_any_child_visual_active(ShopItemTransactionMenuRoot *root);
extern s32 menu_input_fires(s32 pad, s32 button);
extern void shop_release_child_visuals(ShopItemTransactionMenuRoot *root);
extern void *menu_sound_play(s32 sound);
extern void menu_sound_play_replacing(s32 sound);
extern s32 shop_transaction_cursor_item(ShopItemTransactionMenuRoot *root);
extern s32 shop_comparison_kind(s32 value);
extern void list_cursor_reset_display_position(ShopItemTransactionMenuObject *object);
extern void shop_set_description_text(void *value);
extern u32 item_description_text(s32 value);
extern u32 shop_sell_count_step(s32 mode, s16 *count, u16 key);
extern s32 panel_record_is_animating(ShopItemTransactionMenuVisual *visual);
extern void list_window_draw_quantity_label(ShopItemTransactionMenuRoot *root, u32 mode, f32 y);
extern void shop_pay_out_pending_gold(ShopItemTransactionMenuRoot *root);
extern void inventory_remove_count(s16 id, s32 mode);
extern void shop_release_child_task_slot(ShopItemTransactionMenuRoot *root, s32 index);
extern void shop_counter_set_step(ShopItemTransactionMenuRoot *root);

static inline u16 fn_801B7624_item_count(u16 category)
{
    u16 count;

    switch (category) {
    case 0:
        count = shop_screen_task->lists_30->lists[3].count;
        break;
    case 1:
        count = shop_screen_task->lists_30->lists[0].count;
        break;
    case 2:
        count = shop_screen_task->lists_30->lists[1].count;
        break;
    case 3:
        count = shop_screen_task->lists_30->lists[2].count;
        break;
    case 4:
        count = shop_screen_task->lists_30->lists[4].count;
        break;
    default:
        count = 0;
        break;
    }
    return count;
}

static inline u16 fn_801B7624_page_count(u16 category)
{
    u16 count = fn_801B7624_item_count(category);
    s32 pages = count / 6;

    return pages + (count - pages * 6 != 0);
}

static inline u32 fn_801B7624_total_items(void)
{
    u32 total;

    total = shop_screen_task->lists_30->lists[3].count;
    total += shop_screen_task->lists_30->lists[0].count;
    total += shop_screen_task->lists_30->lists[1].count;
    total += shop_screen_task->lists_30->lists[2].count;
    total += shop_screen_task->lists_30->lists[4].count;
    return total;
}

static inline void fn_801B7624_load_lists(ShopItemTransactionMenuRoot *root)
{
    root->lists_30->lists[3].count = shop_list_sellable_items(game_progress.tables_354[3], root->lists_30->lists[3].items, 0x50);
    root->lists_30->lists[0].count = shop_list_sellable_items(game_progress.tables_354[0], root->lists_30->lists[0].items, 0x50);
    root->lists_30->lists[1].count = shop_list_sellable_items(game_progress.tables_354[1], root->lists_30->lists[1].items, 0x50);
    root->lists_30->lists[2].count = shop_list_sellable_items(game_progress.tables_354[2], root->lists_30->lists[2].items, 0x50);
    root->lists_30->lists[4].count = shop_list_buy_back_items(root->lists_30->lists[4].items);
}

static inline void fn_801B7624_update_money(ShopItemTransactionMenuRoot *root)
{
    shop_screen_task->state_24->field_11c = shop_sell_count_step(0, &root->state_24->field_04, shop_transaction_cursor_item(root));
    shop_screen_task->state_24->field_120 = shop_screen_task->state_24->field_11c + game_progress.bonus_34c;
    if (shop_screen_task->state_24->field_120 >= 99999999) {
        shop_screen_task->state_24->field_120 = 999999999;
    }
}

void shop_item_transaction_menu(ShopItemTransactionMenuRoot *root)
{
    ShopItemTransactionMenuObject *list;
    u16 count;
    u16 page;
    ShopItemTransactionMenuObject *browser;
    u16 row;

    switch (root->state_24->mode_03) {
    case 0:
        *root->state_24->object_204->flag_24 = 1;
        *root->state_24->object_20c->flag_24 = 1;
        root->state_24->object_214 = shop_text_window_create(root, -4450.0f);
        root->state_24->object_218 = shop_create_item_list_panel(root);
        root->state_24->object_21c = shop_item_detail_panel_create(root);
        root->state_24->mode_03 = 1;
        root->state_24->object_200 = shop_price_panel_create(root, 1);
        *root->state_24->object_200->flag_24 = 1;
        menu_input_repeat_reset();
        shop_init_entry_table();
        fn_801B7624_load_lists(root);
        break;
    case 1:
        panel_record_start_two_axis(root->state_24->object_214->visual_28, 6, 4, 24.0f, 384.0f);
        panel_record_set_animation_state(root->state_24->object_214->visual_28, 15, 0);
        panel_record_start_transition(root->state_24->object_218->visual_28, 6, 4, 240.0f);
        panel_record_set_animation_state(root->state_24->object_218->visual_28, 15, 0);
        root->state_24->mode_03 = 2;
        shop_step_item_category(root, 0);
        break;
    case 2:
        if (shop_any_child_visual_active(root) == 0 || menu_input_fires(0, 2) != 0) {
            shop_release_child_visuals(root);
            root->state_24->mode_03 = 3;
            root->state_24->object_218->extra_38->field_0a = 1;
        }
        break;
    case 3:
        browser = root->state_24->object_218;
        if (menu_input_fires(0, 1) != 0) {
            root->state_24->mode_03 = 15;
            root->state_24->object_218->extra_38->field_0a = 0;
            break;
        }
        if (menu_input_fires(0, 6) != 0) {
            if (fn_801B7624_total_items() != 0) {
                count = browser->cursor_30->category_1c;
                shop_step_item_category(root, 3);
                if (count != browser->cursor_30->category_1c) {
                    menu_sound_play(4);
                }
            }
            break;
        }
        if (menu_input_fires(0, 7) != 0) {
            if (fn_801B7624_total_items() != 0) {
                count = browser->cursor_30->category_1c;
                shop_step_item_category(root, 2);
                if (count != browser->cursor_30->category_1c) {
                    menu_sound_play(4);
                }
            }
            break;
        }
        if (menu_input_fires(0, 4) != 0) {
            ShopItemTransactionMenuCursor *cursor = root->state_24->object_218->cursor_30;
            u16 last;

            if (fn_801B7624_item_count(cursor->category_1c) == 0) {
                break;
            }
            count = fn_801B7624_item_count(cursor->category_1c);
            if (count >= (cursor->page_18 + 1) * 6) {
                last = 6;
            } else {
                last = count % 6;
            }
            browser->cursor_30->row_1a = last - 1;
        } else if (menu_input_fires(0, 5) != 0) {
            if (fn_801B7624_item_count(root->state_24->object_218->cursor_30->category_1c) == 0) {
                break;
            }
            browser->cursor_30->row_1a = 0;
        } else {
            if ((pad_record_table[0]->flags_08 & 0x100) == 0) {
                break;
            }
            if (fn_801B7624_total_items() == 0) {
                root->state_24->mode_03 = 15;
                root->state_24->object_218->extra_38->field_0a = 0;
                break;
            }
            if (fn_801B7624_item_count(root->state_24->object_218->cursor_30->category_1c) == 0) {
                goto no_items;
            }
            menu_sound_play_replacing(2);
        }
        root->state_24->mode_03 = 4;
        root->state_24->object_21c->visual_28->field_52 = (u8)shop_comparison_kind(shop_transaction_cursor_item(root));
        break;
    no_items:
        menu_sound_play_replacing(3);
        break;
    case 4:
        panel_record_start_transition(root->state_24->object_21c->visual_28, 3, 4, 328.0f);
        panel_record_set_animation_state(root->state_24->object_21c->visual_28, 15, 0);
        root->state_24->mode_03 = 5;
        list_cursor_reset_display_position(root->state_24->object_218);
        break;
    case 5:
        if (shop_any_child_visual_active(root) == 0 || (pad_record_table[0]->flags_08 & 0x100) != 0) {
            ShopItemTransactionMenuObject *object;

            shop_release_child_visuals(root);
            root->state_24->mode_03 = 6;
            root->state_24->object_218->field_19 = 1;
            object = root->state_24->object_218;
            object->extra_38->field_0a = fn_801B7624_page_count(object->cursor_30->category_1c) > 1;
            root->state_24->object_218->cursor_30->mode_1e = 2;
        }
        break;
    case 6:
        list = root->state_24->object_218;
        row = list->cursor_30->row_1a;
        page = list->cursor_30->page_18;
        if (menu_input_fires(0, 1) != 0) {
            panel_record_start_transition(root->state_24->object_21c->visual_28, 3, 5, 648.0f);
            panel_record_set_animation_state(root->state_24->object_21c->visual_28, 15, 0);
            shop_set_description_text(0);
            root->state_24->mode_03 = 7;
            break;
        }
        if (menu_input_fires(0, 4) != 0) {
            if (list->cursor_30->row_1a == 0) {
                panel_record_start_transition(root->state_24->object_21c->visual_28, 3, 5, 648.0f);
                panel_record_set_animation_state(root->state_24->object_21c->visual_28, 15, 0);
                shop_set_description_text(0);
                root->state_24->mode_03 = 7;
                break;
            }
            list->cursor_30->row_1a--;
            goto moved;
        }
        if (menu_input_fires(0, 5) != 0) {
            ShopItemTransactionMenuCursor *cursor = root->state_24->object_218->cursor_30;
            u16 last;

            count = fn_801B7624_item_count(cursor->category_1c);
            if (count >= (cursor->page_18 + 1) * 6) {
                last = 6;
            } else {
                last = count % 6;
            }
            if (list->cursor_30->row_1a == last - 1) {
                panel_record_start_transition(root->state_24->object_21c->visual_28, 3, 5, 648.0f);
                panel_record_set_animation_state(root->state_24->object_21c->visual_28, 15, 0);
                shop_set_description_text(0);
                root->state_24->mode_03 = 7;
                break;
            }
            list->cursor_30->row_1a++;
        moved:
            list->cursor_30->field_14 = 0;
            if (list->cursor_30->row_1a != row) {
                menu_sound_play(4);
            }
        } else if (menu_input_fires(0, 6) != 0) {
            ShopItemTransactionMenuCursor *cursor = list->cursor_30;

            if (cursor->page_18 == 0) {
                cursor->page_18 = fn_801B7624_page_count(root->state_24->object_218->cursor_30->category_1c) - 1;
            } else {
                cursor->page_18--;
            }
            if (page != list->cursor_30->page_18) {
                menu_sound_play(4);
                list->cursor_30->field_14 = 0;
                list->cursor_30->row_1a = 0;
                list->extra_38->field_0c = 0;
            }
        } else if (menu_input_fires(0, 7) != 0) {
            if (fn_801B7624_page_count(root->state_24->object_218->cursor_30->category_1c) == 1) {
                break;
            }
            list->cursor_30->page_18++;
            if (list->cursor_30->page_18 >
                fn_801B7624_page_count(root->state_24->object_218->cursor_30->category_1c) - 1) {
                list->cursor_30->page_18 = 0;
                list->cursor_30->row_1a = 0;
            }
            if (page != list->cursor_30->page_18) {
                menu_sound_play(4);
                list->cursor_30->field_14 = 0;
                list->cursor_30->row_1a = 0;
                list->extra_38->field_0c = 0;
            }
        } else if ((pad_record_table[0]->flags_08 & 0x100) != 0) {
            root->state_24->field_04 = 1;
            if ((s32)shop_sell_count_step(0, &root->state_24->field_04, shop_transaction_cursor_item(root)) != -1) {
                *root->state_24->object_200->flag_24 = 0;
                panel_record_start_transition(root->state_24->object_200->visual_28, 6, 4, -8.0f);
                panel_record_set_animation_state(root->state_24->object_200->visual_28, 15, 3);
                fn_801B7624_update_money(root);
                root->state_24->mode_03 = 8;
                root->state_24->object_218->extra_38->field_0a = 0;
                menu_sound_play_replacing(2);
            } else {
                menu_sound_play_replacing(3);
            }
        }
        root->state_24->object_21c->visual_28->field_52 = (u8)shop_comparison_kind(shop_transaction_cursor_item(root));
        list_cursor_reset_display_position(list);
        if ((s16)shop_transaction_cursor_item(root) != -1) {
            shop_set_description_text((void *)item_description_text(shop_transaction_cursor_item(root)));
        } else {
            shop_set_description_text(0);
        }
        break;
    case 7:
        if (panel_record_is_animating(root->state_24->object_21c->visual_28) == 0 || menu_input_fires(0, 1) != 0) {
            shop_release_child_visuals(root);
            root->state_24->mode_03 = 3;
            root->state_24->object_218->extra_38->field_0a = 1;
            root->state_24->object_218->field_19 = 0;
        }
        break;
    case 8:
        if (shop_any_child_visual_active(root) == 0 || (pad_record_table[0]->flags_08 & 0x100) != 0) {
            shop_release_child_visuals(root);
            root->state_24->mode_03 = 9;
            root->state_24->object_218->cursor_30->mode_1e = 3;
            root->state_24->object_218->visual_28->field_56 = 1;
        }
        break;
    case 9:
        if (menu_input_fires(0, 1) != 0) {
            root->state_24->object_218->cursor_30->mode_1e = 2;
            panel_record_start_transition(root->state_24->object_200->visual_28, 6, 5, -240.0f);
            panel_record_set_animation_state(root->state_24->object_200->visual_28, 15, 0);
            root->state_24->mode_03 = 10;
            root->state_24->field_04 = 1;
            break;
        }
        if (menu_input_fires(0, 4) != 0) {
            shop_sell_count_step(8, &root->state_24->field_04, shop_transaction_cursor_item(root));
        } else if (menu_input_fires(0, 5) != 0) {
            shop_sell_count_step(4, &root->state_24->field_04, shop_transaction_cursor_item(root));
        } else if (menu_input_fires(0, 6) != 0) {
            shop_sell_count_step(1, &root->state_24->field_04, shop_transaction_cursor_item(root));
        } else if (menu_input_fires(0, 7) != 0) {
            shop_sell_count_step(2, &root->state_24->field_04, shop_transaction_cursor_item(root));
        } else {
            if ((pad_record_table[0]->flags_08 & 0x100) != 0) {
                root->state_24->mode_03 = 11;
                root->state_24->object_218->cursor_30->mode_1e = 0xFF;
                panel_record_start_transition(root->state_24->object_21c->visual_28, 6, 5, 648.0f);
                panel_record_set_animation_state(root->state_24->object_21c->visual_28, 15, 0);
                menu_sound_play(2);
                menu_sound_play_replacing(0x19);
                shop_counter_set_step(root);
            }
        }
        root->state_24->field_06 = shop_transaction_cursor_item(root);
        fn_801B7624_update_money(root);
        list_window_draw_quantity_label(root, 8, (f32)(root->state_24->object_218->cursor_30->row_1a * 0x18 + 0xC));
        break;
    case 10:
        if (shop_any_child_visual_active(root) == 0 || menu_input_fires(0, 1) != 0) {
            ShopItemTransactionMenuObject *object;

            shop_release_child_visuals(root);
            object = root->state_24->object_218;
            object->extra_38->field_0a = fn_801B7624_page_count(object->cursor_30->category_1c) > 1;
            *root->state_24->object_200->flag_24 = 1;
            root->state_24->mode_03 = 6;
            root->state_24->object_218->visual_28->field_56 = 0;
        }
        break;
    case 11:
        shop_pay_out_pending_gold(root);
        if (root->state_24->field_11c == 0) {
            if (panel_record_is_animating(root->state_24->object_21c->visual_28) != 0) {
                shop_release_child_visuals(root);
            }
            inventory_remove_count(root->state_24->field_06, root->state_24->field_04 & 0xFF);
            fn_801B7624_load_lists(root);
            if ((s16)shop_transaction_cursor_item(root) == -1) {
                ShopItemTransactionMenuCursor *cursor = root->state_24->object_218->cursor_30;

                if (cursor->row_1a == 0) {
                    if (cursor->page_18 != 0) {
                        cursor->page_18--;
                    }
                } else {
                    cursor->row_1a--;
                }
            }
            shop_set_description_text(0);
            shop_step_item_category(root, 1);
            root->state_24->mode_03 = 12;
            menu_sound_play_replacing(0x18);
            root->state_24->field_124 = 0;
        }
        break;
    case 12:
        root->state_24->mode_03 = 13;
        break;
    case 13:
        panel_record_start_transition(root->state_24->object_200->visual_28, 6, 5, -240.0f);
        panel_record_set_animation_state(root->state_24->object_200->visual_28, 15, 0);
        panel_record_start_transition(root->state_24->object_21c->visual_28, 6, 5, 648.0f);
        panel_record_set_animation_state(root->state_24->object_21c->visual_28, 15, 0);
        root->state_24->mode_03 = 14;
        root->state_24->field_04 = 1;
        break;
    case 14:
        if (shop_any_child_visual_active(root) == 0) {
            *root->state_24->object_200->flag_24 = 1;
            root->state_24->object_218->extra_38->field_0a = 1;
            root->state_24->object_218->field_19 = 0;
            root->state_24->mode_03 = 3;
            root->state_24->object_218->visual_28->field_56 = 0;
        }
        break;
    case 15:
        panel_record_start_two_axis(root->state_24->object_214->visual_28, 6, 5, 640.0f, 480.0f);
        panel_record_set_animation_state(root->state_24->object_214->visual_28, 15, 0);
        panel_record_start_transition(root->state_24->object_218->visual_28, 6, 5, 648.0f);
        panel_record_set_animation_state(root->state_24->object_218->visual_28, 15, 0);
        root->state_24->mode_03 = 16;
        break;
    case 16:
        if (shop_any_child_visual_active(root) == 0 || menu_input_fires(0, 1) != 0) {
            shop_release_child_visuals(root);
            shop_release_child_task_slot(root, 9);
            shop_release_child_task_slot(root, 7);
            shop_release_child_task_slot(root, 8);
            shop_release_child_task_slot(root, 2);
            *root->state_24->object_204->flag_24 = 0;
            *root->state_24->object_20c->flag_24 = 0;
            root->state_24->mode_03 = 17;
        }
        break;
    case 17:
        root->state_19 = 5;
        break;
    }
}
