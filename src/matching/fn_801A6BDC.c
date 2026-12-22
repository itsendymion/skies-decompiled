typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ShopFrame {
    f32 scale_00;
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x10];
    f32 width_1C;
    f32 height_20;
    u8 pad_24[0x32];
    s16 highlight_56;
} ShopFrame;

typedef struct ShopCursor {
    u8 pad_00[8];
    f32 x_08;
    f32 y_0C;
    u8 pad_10[4];
    s16 blink_14;
    u8 pad_16[2];
    u16 page_18;
    u16 row_1A;
    u8 pad_1C[2];
    u8 visible_1E;
} ShopCursor;

typedef struct ShopScroll {
    u8 pad_00[0xA];
    u16 arrows_0A;
    s16 offset_0C;
} ShopScroll;

typedef struct ShopWidget {
    u8 pad_00[0x24];
    u8 *visible_24;
    ShopFrame *frame_28;
    ShopFrame *frame_2C;
    ShopCursor *cursor_30;
    u8 pad_34[4];
    ShopScroll *scroll_38;
} ShopWidget;

typedef struct ShopData {
    u8 pad_00[3];
    u8 state_03;
    s16 quantity_04;
    u16 item_06;
    u8 pad_08;
    u8 usable_09;
    u8 member_0A;
    u8 member_count_0B;
    u8 changed_0C[4];
    s8 members_10[4];
    s16 stats_14[4][4];
    u8 accessory_34;
    u8 pad_35[2];
    u8 ship_37;
    u8 pad_38[0xE4];
    u32 price_11C;
    u32 balance_120;
    u32 step_124;
    u8 pad_128[0xD0];
    ShopWidget *widgets_1F8[19];
} ShopData;

typedef struct ShopListEntry {
    s8 sold_out_00;
    s8 kind_01;
    s16 item_02;
    u8 pad_04[2];
} ShopListEntry;

typedef struct ShopList {
    u8 pad_00[4];
    u16 page_count_04;
    u16 count_06;
    ShopListEntry entries_08[48];
} ShopList;

typedef struct ShopTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    ShopData *data_24;
    u8 pad_28[4];
    ShopList *list_2C;
} ShopTask;

typedef struct ShopInput {
    u32 buttons_00;
    u32 buttons_04;
    u32 buttons_08;
} ShopInput;

typedef struct PartyMember {
    s8 id_00;
    u8 pad_01[5];
    s16 stats_06[3];
    u8 pad_0C[0x18];
} PartyMember;

typedef struct PartyTable {
    u8 pad_00[0x3C];
    PartyMember members_3C[4];
    u8 pad_CC[0xC];
    s16 ship_D8[6][5];
} PartyTable;

typedef struct PartyStatus {
    u8 pad_00[0x6C];
    s16 accessory_6C;
    u8 pad_6E[0x2E];
} PartyStatus;

typedef struct Party {
    u8 pad_00[0x24];
    PartyTable *table_24;
    PartyStatus *status_28;
} Party;

typedef struct ShipLoadout {
    s16 parts_00[5];
    s16 items_0A[4];
} ShipLoadout;

typedef struct ShopSlot {
    u16 widget_00;
    f32 open_x_04;
    f32 close_x_08;
} ShopSlot;

typedef struct ShopConfig {
    u8 pad_00[6];
    s8 mode_06;
    u8 pad_07[0x119];
} ShopConfig;

extern ShopInput *pad_record_table[];
typedef struct ShopSave {
    u8 unknown_0000[0x34C];
    u32 gold_34C;
    u8 unknown_0350[0x1218];
    s8 ship_1568;
    u8 unknown_1569[0x17];
    s16 ship_parts_1580[5];
    s16 ship_items_158A[4];
    u8 unknown_1592[0x10E];
} ShopSave;
extern ShopSave game_progress;
extern u8 party_derived_stats[];
extern ShopConfig script_byte_variables;
extern Party *shop_screen_task;
extern const ShopSlot shop_member_panel_slots[4];

extern const f32 lbl_8034B7B0;
extern const f32 lbl_8034B7B4;
extern const char shop_quantity_label_text[4];
extern const f32 lbl_8034B7BC;
extern const f32 lbl_8034B7C0;
extern const f32 lbl_8034B7C4;
extern const f32 lbl_8034B7C8;
extern const f32 lbl_8034B7CC;
extern const f32 lbl_8034B7D0;
extern const f32 lbl_8034B7D4;
extern const f32 lbl_8034B7D8;
extern const f32 lbl_8034B7DC;
extern const f32 lbl_8034B7E0;
extern const f32 lbl_8034B7E4;
extern const f32 lbl_8034B7E8;
extern const f32 lbl_8034B7EC;
extern const f32 lbl_8034B7F0;
extern const f32 lbl_8034B7F4;
extern const f32 lbl_8034B7F8;
extern const f32 lbl_8034B7FC;

extern void shop_init_entry_table(void);
extern void shop_build_buy_list(ShopTask *task);
extern ShopWidget *shop_text_window_create(ShopTask *task, f32 value);
extern ShopWidget *shop_create_selection_panel(ShopTask *task);
extern ShopWidget *shop_stat_comparison_create(ShopTask *task);
extern ShopWidget *shop_price_panel_create(ShopTask *task, u16 selector);
extern ShopWidget *shop_item_count_line_create(ShopTask *task);
extern ShopWidget *shop_selection_panel_create(ShopTask *task);
extern ShopWidget *shop_equipment_comparison_create(ShopTask *task, u8 mode, u16 selector);
extern ShopWidget *shop_create_member_status_panel(ShopTask *task, u16 kind, u16 member);
extern ShopWidget *shop_option_list_panel_create(ShopTask *task);
extern ShopWidget *shop_create_member_status_panel_alpha(ShopTask *task, u16 index, u16 member, f32 value);
extern ShopWidget *shop_titled_mode_box_create(ShopTask *task, u16 index, u16 flag, f32 value);
extern void panel_record_start_two_axis(ShopFrame *frame, s32 duration, s32 mode, f32 x, f32 y);
extern void panel_record_start_transition(ShopFrame *frame, s32 duration, s32 mode, f32 value);
extern void panel_record_set_animation_state(ShopFrame *frame, u16 command, u16 subcode);
extern s32 panel_record_is_animating(ShopFrame *frame);
extern u32 item_description_text(s32 item);
extern void shop_set_description_text(u32 value);
extern void shop_point_detail_window_at_item(ShopWidget *widget, u16 item);
extern void shop_stat_comparison_set_item(ShopWidget *widget, u16 item);
extern void shop_release_child_visuals(ShopTask *task);
extern void shop_release_child_task_slot(ShopTask *task, u16 index);
extern void shop_reset_party_select_children(ShopTask *task);
extern s32 shop_check_party_members(ShopTask *task);
extern s32 shop_check_four_members(ShopTask *task);
extern int shop_move_five_way_selector(ShopTask *task);
extern int menu_input_fires(int controller, int input);
extern void *menu_sound_play(s16 index);
extern void menu_sound_play_replacing(s16 index);
extern void shop_store_item_free_count(s16 item);
extern s32 item_base_price(s32 item);
extern u8 shop_buy_count_step(s32 mode, u8 current, u16 item);
extern u8 shop_moon_stone_step(s32 step, u8 current);
extern f32 text_style_get_depth(void);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern void text_style_set_depth(f32 scale);
extern void text_queue_at_position(s16 x, s16 y, const char *text);
extern void text_queue_number(s16 x, s32 y, s32 value, s32 format);
extern void text_colour_stack_pop(int amount);
extern void shop_counter_set_step(ShopTask *task);
extern void inventory_add_count(s16 item, u8 quantity);
extern s32 item_category(s16 item);
extern u8 shop_count_rows_able_to_equip(s16 item);
extern u8 shop_first_row_able_to_equip(s16 item);
extern s32 shop_row_weapon_element(u8 member);
extern void shop_row_set_weapon_element(u8 member, s8 accessory);
extern s32 equipment_check_usable(s32 member, s16 item);
extern s32 shop_row_has_equipped(s16 item, u8 member);
extern void shop_row_equip_item(u16 item, u8 member);
extern void shop_preview_member_equipment(s16 item, s32 member);
extern int ship_cannon_slot_kind(int item);
extern void shop_preview_ship_part(s16 item, s32 slot);
extern s8 moon_stones_owned_mask(void);
extern void party_member_set_accessory(s32 member, s16 item);
extern void party_member_set_armor(s32 member, s16 item);
extern void ship_stats_selectors_apply_to(void *configuration, void *state);
extern void shop_copy_ship(void);

static inline ShopListEntry *shop_entry(ShopTask *task, ShopCursor *cursor)
{
    return &task->list_2C->entries_08[(u8)cursor->row_1A + (u8)cursor->page_18 * 6];
}

static inline void shop_update_price(ShopTask *task)
{
    u16 unit;
    s32 balance;

    unit = item_base_price((s16)task->data_24->item_06);
    task->data_24->price_11C = unit * task->data_24->quantity_04;
    balance = game_progress.gold_34C - task->data_24->price_11C;
    task->data_24->balance_120 = balance <= 0 ? 0 : balance;
}

static inline void shop_open_members(ShopTask *task)
{
    panel_record_start_transition(task->data_24->widgets_1F8[0]->frame_28, 6, 5, lbl_8034B7E0);
    panel_record_set_animation_state(task->data_24->widgets_1F8[0]->frame_28, 15, 0);
    panel_record_start_transition(task->data_24->widgets_1F8[3]->frame_28, 6, 5, lbl_8034B7E0);
    panel_record_set_animation_state(task->data_24->widgets_1F8[3]->frame_28, 15, 2);
    panel_record_start_transition(task->data_24->widgets_1F8[1]->frame_28, 6, 5, lbl_8034B7E0);
    panel_record_set_animation_state(task->data_24->widgets_1F8[1]->frame_28, 15, 4);
    panel_record_start_transition(task->data_24->widgets_1F8[2]->frame_28, 6, 5, lbl_8034B7DC);
    panel_record_set_animation_state(task->data_24->widgets_1F8[2]->frame_28, 15, 6);
    panel_record_start_transition(task->data_24->widgets_1F8[8]->frame_28, 6, -1, lbl_8034B7E4);
    panel_record_set_animation_state(task->data_24->widgets_1F8[8]->frame_28, 15, 0);
    panel_record_start_two_axis(task->data_24->widgets_1F8[7]->frame_28, 6, -1, lbl_8034B7E8, lbl_8034B7EC);
    panel_record_set_animation_state(task->data_24->widgets_1F8[7]->frame_28, 15, 2);
    *task->data_24->widgets_1F8[9]->visible_24 = 1;
    task->data_24->state_03 = 8;
}

static inline void shop_show_windows(ShopTask *task)
{
    *task->data_24->widgets_1F8[0]->visible_24 = 1;
    *task->data_24->widgets_1F8[3]->visible_24 = 1;
    *task->data_24->widgets_1F8[1]->visible_24 = 1;
    *task->data_24->widgets_1F8[2]->visible_24 = 1;
    *task->data_24->widgets_1F8[8]->visible_24 = 1;
    *task->data_24->widgets_1F8[7]->visible_24 = 1;
}

static inline void shop_open_compare(ShopTask *task)
{
    panel_record_start_transition(task->data_24->widgets_1F8[10]->frame_28, 6, -1, lbl_8034B7F0);
    panel_record_set_animation_state(task->data_24->widgets_1F8[10]->frame_28, 15, 0);
    panel_record_start_transition(task->data_24->widgets_1F8[10]->frame_2C, 6, -1, lbl_8034B7F0);
    panel_record_set_animation_state(task->data_24->widgets_1F8[10]->frame_2C, 15, 2);
    panel_record_start_transition(task->data_24->widgets_1F8[11]->frame_28, 6, -1, lbl_8034B7F0);
    panel_record_set_animation_state(task->data_24->widgets_1F8[11]->frame_28, 15, 4);
    panel_record_start_transition(task->data_24->widgets_1F8[11]->frame_2C, 6, -1, lbl_8034B7F0);
    panel_record_set_animation_state(task->data_24->widgets_1F8[11]->frame_2C, 15, 6);
}

static inline void shop_close_compare(ShopTask *task)
{
    panel_record_start_transition(task->data_24->widgets_1F8[10]->frame_28, 6, -1, lbl_8034B7E4);
    panel_record_set_animation_state(task->data_24->widgets_1F8[10]->frame_28, 15, 6);
    panel_record_start_transition(task->data_24->widgets_1F8[10]->frame_2C, 6, -1, lbl_8034B7E4);
    panel_record_set_animation_state(task->data_24->widgets_1F8[10]->frame_2C, 15, 4);
    panel_record_start_transition(task->data_24->widgets_1F8[11]->frame_28, 6, -1, lbl_8034B7E4);
    panel_record_set_animation_state(task->data_24->widgets_1F8[11]->frame_28, 15, 2);
    panel_record_start_transition(task->data_24->widgets_1F8[11]->frame_2C, 6, -1, lbl_8034B7E4);
    panel_record_set_animation_state(task->data_24->widgets_1F8[11]->frame_2C, 15, 0);
}

static inline void shop_place_cursor(ShopWidget *widget)
{
    widget->cursor_30->y_0C = widget->cursor_30->row_1A * 24;
    widget->cursor_30->x_08 = lbl_8034B7C4;
}

/* Block-scoped expansion: the button/frame/command locals belong to the
   caller scope, not to an inlined helper (inline-helper locals colour
   differently). */
#define SHOP_HIGHLIGHT(task)                                                  \
    do {                                                                      \
        ShopWidget *button;                                                   \
        ShopFrame *frame;                                                     \
        s32 command;                                                          \
                                                                              \
        command = 0x14;                                                       \
        if ((task)->data_24->member_0A == 0) {                                \
            command = 0x15;                                                   \
        }                                                                     \
        panel_record_set_animation_state((task)->data_24->widgets_1F8[14]->frame_28, command, 0);  \
        button = (task)->data_24->widgets_1F8[15];                            \
        if (button != 0) {                                                    \
            frame = button->frame_28;                                         \
            command = 0x14;                                                   \
            if ((task)->data_24->member_0A == 1) {                            \
                command = 0x15;                                               \
            }                                                                 \
            panel_record_set_animation_state(frame, command, 0);                                   \
        }                                                                     \
        button = (task)->data_24->widgets_1F8[16];                            \
        if (button != 0) {                                                    \
            frame = button->frame_28;                                         \
            command = 0x14;                                                   \
            if ((task)->data_24->member_0A == 2) {                            \
                command = 0x15;                                               \
            }                                                                 \
            panel_record_set_animation_state(frame, command, 0);                                   \
        }                                                                     \
        button = (task)->data_24->widgets_1F8[17];                            \
        if (button != 0) {                                                    \
            frame = button->frame_28;                                         \
            command = 0x14;                                                   \
            if ((task)->data_24->member_0A == 3) {                            \
                command = 0x15;                                               \
            }                                                                 \
            panel_record_set_animation_state(frame, command, 0);                                   \
        }                                                                     \
        command = 0x14;                                                       \
        if ((task)->data_24->member_0A == 4) {                                \
            command = 0x15;                                                   \
        }                                                                     \
        panel_record_set_animation_state((task)->data_24->widgets_1F8[18]->frame_28, command, 0);  \
    } while (0)

static inline void shop_return_to_list(ShopTask *task)
{
    task->data_24->state_03 = 3;
    task->data_24->widgets_1F8[8]->scroll_38->arrows_0A = task->list_2C->page_count_04 > 1;
}

static inline void shop_mark_changed(const ShopTask *task, u8 changed)
{
    task->data_24->changed_0C[task->data_24->member_0A] = changed;
}

static inline u8 shop_selected_member(ShopTask *task)
{
    u8 member;

    member = task->data_24->member_0A;
    return member;
}

void shop_buy_and_equip_menu(ShopTask *task)
{
    s32 count;
    ShopWidget *list;
    s32 page;
    s32 row;
    s32 i;
    u32 usable;
    s32 subcode;
    f32 value;
    f32 scale;
    f32 y;
    s32 before;
    u8 member;
    s8 selected;
    u32 index;
    s32 k;

    switch (task->data_24->state_03) {
    case 0:
        shop_init_entry_table();
        shop_build_buy_list(task);
        *task->data_24->widgets_1F8[4]->visible_24 = 1;
        *task->data_24->widgets_1F8[5]->visible_24 = 1;
        task->data_24->widgets_1F8[7] = shop_text_window_create(task, lbl_8034B7C0);
        task->data_24->widgets_1F8[8] = shop_create_selection_panel(task);
        task->data_24->widgets_1F8[9] = shop_stat_comparison_create(task);
        task->data_24->widgets_1F8[2] = shop_price_panel_create(task, 0);
        *task->data_24->widgets_1F8[2]->visible_24 = 1;
        task->data_24->widgets_1F8[8]->cursor_30->page_18 = 0;
        task->data_24->widgets_1F8[8]->cursor_30->row_1A = 0;
        task->data_24->quantity_04 = 1;
        task->data_24->state_03 = 1;
        shop_place_cursor(task->data_24->widgets_1F8[8]);
    case 1:
        panel_record_start_two_axis(task->data_24->widgets_1F8[7]->frame_28, 6, -1, lbl_8034B7C8, lbl_8034B7CC);
        panel_record_set_animation_state(task->data_24->widgets_1F8[7]->frame_28, 15, 0);
        shop_set_description_text(item_description_text(shop_entry(task, task->data_24->widgets_1F8[8]->cursor_30)->item_02));
        panel_record_start_transition(task->data_24->widgets_1F8[8]->frame_28, 6, -1, lbl_8034B7D0);
        panel_record_set_animation_state(task->data_24->widgets_1F8[8]->frame_28, 15, 0);
        shop_point_detail_window_at_item(task->data_24->widgets_1F8[9],
                    shop_entry(task, task->data_24->widgets_1F8[8]->cursor_30)->item_02);
        task->data_24->state_03 = 2;
        break;

    case 2:
        if (panel_record_is_animating(task->data_24->widgets_1F8[7]->frame_28) == 0 ||
            (pad_record_table[0]->buttons_08 & 0x100) != 0) {
            shop_release_child_visuals(task);
            task->data_24->widgets_1F8[8]->scroll_38->arrows_0A = task->list_2C->page_count_04 > 1;
            task->data_24->state_03 = 3;
        }
        break;

    case 3:
        list = task->data_24->widgets_1F8[8];
        page = list->cursor_30->page_18;
        row = list->cursor_30->row_1A;
        if (menu_input_fires(0, 1) != 0) {
            task->data_24->state_03 = 0x18;
            task->data_24->widgets_1F8[8]->scroll_38->arrows_0A = 0;
            menu_sound_play(5);
            goto move_cursor;
        } else if (menu_input_fires(0, 4) != 0) {
            if (list->cursor_30->row_1A == 0) {
                list->cursor_30->row_1A = 5;
                for (i = 0; i < 6 - list->cursor_30->row_1A; i++) {
                    if (task->list_2C->entries_08[(u8)list->cursor_30->row_1A +
                                                  (u8)list->cursor_30->page_18 * 6].item_02 != -1) {
                        break;
                    }
                    list->cursor_30->row_1A--;
                }
            } else {
                list->cursor_30->row_1A--;
            }
        } else if (menu_input_fires(0, 5) != 0) {
            list->cursor_30->row_1A++;
            if (list->cursor_30->row_1A == 6) {
                list->cursor_30->row_1A = 0;
            }
            if (shop_entry(task, list->cursor_30)->item_02 == -1) {
                list->cursor_30->row_1A = 0;
            }
        } else if (menu_input_fires(0, 6) != 0) {
            if (list->cursor_30->page_18 == 0) {
                list->cursor_30->page_18 = task->list_2C->page_count_04;
            }
            list->cursor_30->page_18--;
            if (page != list->cursor_30->page_18) {
                task->data_24->widgets_1F8[8]->scroll_38->offset_0C = 0;
            }
            goto snap_row;
        } else if (menu_input_fires(0, 7) != 0) {
            list->cursor_30->page_18++;
            if (list->cursor_30->page_18 == task->list_2C->page_count_04) {
                list->cursor_30->page_18 = 0;
            }
            if (page != list->cursor_30->page_18) {
                task->data_24->widgets_1F8[8]->scroll_38->offset_0C = 0;
            }
        snap_row:
            if (shop_entry(task, list->cursor_30)->item_02 == -1) {
                for (i = 0; i < 6 - list->cursor_30->row_1A; i++) {
                    if (task->list_2C->entries_08[(u8)list->cursor_30->row_1A +
                                                  (u8)list->cursor_30->page_18 * 6].item_02 != -1) {
                        break;
                    }
                    list->cursor_30->row_1A--;
                }
            }
        } else {
            goto no_move;
        }
        if (page != list->cursor_30->page_18 || row != list->cursor_30->row_1A) {
            menu_sound_play(4);
        }
        list = task->data_24->widgets_1F8[8];
        shop_stat_comparison_set_item(task->data_24->widgets_1F8[9], shop_entry(task, list->cursor_30)->item_02);
        list->cursor_30->blink_14 = 0;
        goto move_cursor;
    no_move:
        if ((pad_record_table[0]->buttons_08 & 0x100) != 0) {
            ShopListEntry *entry = shop_entry(task, task->data_24->widgets_1F8[8]->cursor_30);

            if (entry->sold_out_00 == 0) {
                task->data_24->item_06 = entry->item_02;
                shop_store_item_free_count(task->data_24->item_06);
                task->data_24->quantity_04 = 1;
                shop_update_price(task);
                panel_record_start_transition(task->data_24->widgets_1F8[9]->frame_28, 6, -1, lbl_8034B7D4);
                panel_record_set_animation_state(task->data_24->widgets_1F8[9]->frame_28, 15, 0);
                *task->data_24->widgets_1F8[2]->visible_24 = 0;
                panel_record_start_transition(task->data_24->widgets_1F8[2]->frame_28, 6, -1, lbl_8034B7D8);
                panel_record_set_animation_state(task->data_24->widgets_1F8[2]->frame_28, 15, 1);
                task->data_24->widgets_1F8[8]->scroll_38->arrows_0A = 0;
                menu_sound_play_replacing(2);
                task->data_24->state_03 = 4;
            } else {
                menu_sound_play_replacing(3);
            }
        }
    move_cursor:
        shop_place_cursor(task->data_24->widgets_1F8[8]);
        shop_set_description_text(item_description_text(shop_entry(task, task->data_24->widgets_1F8[8]->cursor_30)->item_02));
        break;

    case 4:
        if (panel_record_is_animating(task->data_24->widgets_1F8[2]->frame_28) == 0 &&
            panel_record_is_animating(task->data_24->widgets_1F8[9]->frame_28) == 0) {
            task->data_24->state_03 = 5;
            *task->data_24->widgets_1F8[9]->visible_24 = 1;
            task->data_24->widgets_1F8[8]->cursor_30->visible_1E = 1;
        } else if ((pad_record_table[0]->buttons_08 & 0x100) != 0) {
            shop_release_child_visuals(task);
        }
        break;

    case 5:
        if (menu_input_fires(0, 1) != 0) {
            task->data_24->state_03 = 9;
            menu_sound_play(5);
        close_quantity:
            task->data_24->widgets_1F8[8]->cursor_30->visible_1E = 0;
            *task->data_24->widgets_1F8[9]->visible_24 = 0;
            panel_record_start_transition(task->data_24->widgets_1F8[9]->frame_28, 6, -1, lbl_8034B7D8);
            panel_record_set_animation_state(task->data_24->widgets_1F8[9]->frame_28, 15, 2);
            panel_record_start_transition(task->data_24->widgets_1F8[2]->frame_28, 6, -1, lbl_8034B7DC);
            panel_record_set_animation_state(task->data_24->widgets_1F8[2]->frame_28, 15, 0);
            break;
        }
        if (menu_input_fires(0, 4) != 0) {
            task->data_24->quantity_04 =
                shop_buy_count_step(8, task->data_24->quantity_04, task->data_24->item_06);
        } else if (menu_input_fires(0, 5) != 0) {
            task->data_24->quantity_04 =
                shop_buy_count_step(4, task->data_24->quantity_04, task->data_24->item_06);
        } else if (menu_input_fires(0, 6) != 0) {
            task->data_24->quantity_04 =
                shop_buy_count_step(1, task->data_24->quantity_04, task->data_24->item_06);
        } else if (menu_input_fires(0, 7) != 0) {
            task->data_24->quantity_04 =
                shop_buy_count_step(2, task->data_24->quantity_04, task->data_24->item_06);
        } else if ((pad_record_table[0]->buttons_08 & 0x100) != 0) {
            task->data_24->state_03 = 6;
            task->data_24->widgets_1F8[8]->cursor_30->visible_1E = 0xFF;
            menu_sound_play(2);
            menu_sound_play_replacing(0x19);
        }
        y = task->data_24->widgets_1F8[8]->cursor_30->row_1A * 24 + 12;
        scale = text_style_get_depth();
        text_colour_stack_push();
        text_style_set_colour(0xFF2222F0);
        text_style_set_depth(lbl_8034B7B0 + task->data_24->widgets_1F8[8]->frame_28->scale_00);
        {
            ShopFrame *frame = task->data_24->widgets_1F8[8]->frame_28;

            text_queue_at_position(lbl_8034B7B4 + (frame->x_04 + frame->width_1C),
                        y + (frame->y_08 - frame->height_20), shop_quantity_label_text);
        }
        {
            ShopFrame *frame = task->data_24->widgets_1F8[8]->frame_28;

            text_queue_number(lbl_8034B7BC + (frame->x_04 + frame->width_1C),
                        y + (frame->y_08 - frame->height_20), task->data_24->quantity_04,
                        0xC002);
        }
        text_colour_stack_pop(1);
        text_style_set_depth(scale);
        shop_update_price(task);
        shop_counter_set_step(task);
        break;

    case 6:
        if ((pad_record_table[0]->buttons_08 & 0x100) != 0) {
            game_progress.gold_34C -= task->data_24->price_11C;
            task->data_24->price_11C = 0;
        } else if (task->data_24->price_11C <= task->data_24->step_124) {
            game_progress.gold_34C -= task->data_24->price_11C;
            task->data_24->price_11C = 0;
        } else {
            task->data_24->price_11C -= task->data_24->step_124;
            game_progress.gold_34C -= task->data_24->step_124;
        }
        if (task->data_24->price_11C == 0) {
            inventory_add_count(task->data_24->item_06, task->data_24->quantity_04);
            shop_build_buy_list(task);
            task->data_24->state_03 = 7;
            menu_sound_play_replacing(0x18);
            task->data_24->step_124 = 0;
        }
        break;

    case 7:
        task->data_24->members_10[0] = task->data_24->members_10[1] =
            task->data_24->members_10[2] = task->data_24->members_10[3] = -1;
        task->data_24->member_count_0B = 0;
        task->data_24->widgets_1F8[14] = task->data_24->widgets_1F8[15] =
            task->data_24->widgets_1F8[16] = task->data_24->widgets_1F8[17] = 0;
        shop_store_item_free_count(task->data_24->item_06);
        task->data_24->stats_14[0][0] = task->data_24->stats_14[0][1] =
            task->data_24->stats_14[0][2] = task->data_24->stats_14[0][3] = 0;
        task->data_24->stats_14[1][0] = task->data_24->stats_14[1][1] =
            task->data_24->stats_14[1][2] = task->data_24->stats_14[1][3] = 0;
        task->data_24->stats_14[2][0] = task->data_24->stats_14[2][1] =
            task->data_24->stats_14[2][2] = task->data_24->stats_14[2][3] = 0;
        task->data_24->stats_14[3][0] = task->data_24->stats_14[3][1] =
            task->data_24->stats_14[3][2] = task->data_24->stats_14[3][3] = 0;
        switch (item_category(task->data_24->item_06)) {
        case 0:
            if (shop_count_rows_able_to_equip(task->data_24->item_06)) {
                task->data_24->members_10[0] = shop_first_row_able_to_equip(task->data_24->item_06);
                task->data_24->accessory_34 = shop_row_weapon_element(task->data_24->members_10[0]);
                task->data_24->member_count_0B = 1;
                shop_open_members(task);
            } else {
                task->data_24->state_03 = 10;
            }
            break;
        case 1:
        case 2:
            task->data_24->member_0A = 0;
            for (i = 0; i < 4; i++) {
                if (equipment_check_usable(shop_screen_task->table_24->members_3C[i].id_00,
                                task->data_24->item_06) != 0) {
                    task->data_24->members_10[task->data_24->member_count_0B] = i;
                    task->data_24->stats_14[i][0] = shop_screen_task->table_24->members_3C[i].stats_06[0];
                    task->data_24->stats_14[i][1] = shop_screen_task->table_24->members_3C[i].stats_06[1];
                    task->data_24->stats_14[i][2] = shop_screen_task->table_24->members_3C[i].stats_06[2];
                    task->data_24->member_count_0B++;
                    if (shop_row_has_equipped(task->data_24->item_06, i) != 0) {
                        task->data_24->member_0A++;
                    }
                }
            }
            if (task->data_24->member_0A == task->data_24->member_count_0B) {
                task->data_24->member_0A = 4;
            }
            if (task->data_24->member_count_0B == 0) {
                task->data_24->state_03 = 10;
            } else {
                shop_open_members(task);
            }
            break;
        case 5:
        case 6:
            switch (script_byte_variables.mode_06) {
            case 0:
            case 1:
            case 2:
            case 3:
            case 4:
            case 12:
                task->data_24->state_03 = 10;
                break;
            default:
                if (equipment_check_usable(0, task->data_24->item_06) == 2 &&
                    game_progress.ship_1568 != -1) {
                    shop_open_members(task);
                } else {
                    task->data_24->state_03 = 10;
                }
                break;
            }
            break;
        case 3:
        case 4:
        case 7:
            task->data_24->state_03 = 10;
            break;
        }
        break;

    case 8:
        if (panel_record_is_animating(task->data_24->widgets_1F8[2]->frame_28) != 0) {
            if ((pad_record_table[0]->buttons_08 & 0x100) == 0) {
                break;
            }
            shop_release_child_visuals(task);
        }
        switch (item_category(task->data_24->item_06)) {
        case 0:
            shop_show_windows(task);
            task->data_24->member_0A = 0;
            task->data_24->widgets_1F8[12] = shop_item_count_line_create(task);
            task->data_24->widgets_1F8[18] = shop_selection_panel_create(task);
            task->data_24->widgets_1F8[10] = shop_equipment_comparison_create(task, 0, task->data_24->members_10[0]);
            task->data_24->widgets_1F8[11] = shop_equipment_comparison_create(task, 1, task->data_24->members_10[0]);
            task->data_24->widgets_1F8[13] = shop_create_member_status_panel(task, 0, task->data_24->members_10[0]);
            panel_record_start_transition(task->data_24->widgets_1F8[13]->frame_28, 6, 4, lbl_8034B7D8);
            panel_record_set_animation_state(task->data_24->widgets_1F8[13]->frame_28, 15, 2);
            task->data_24->stats_14[0][0] =
                shop_screen_task->table_24->members_3C[task->data_24->members_10[0]].stats_06[0];
            shop_preview_member_equipment(task->data_24->item_06, task->data_24->members_10[0]);
            task->data_24->widgets_1F8[14] = shop_option_list_panel_create(task);
            task->data_24->widgets_1F8[14]->cursor_30->page_18 =
                shop_moon_stone_step(0, shop_row_weapon_element(task->data_24->members_10[0]));
            task->data_24->changed_0C[task->data_24->members_10[0]] = 0;
            panel_record_start_transition(task->data_24->widgets_1F8[14]->frame_28, 6, 4, lbl_8034B7D8);
            panel_record_set_animation_state(task->data_24->widgets_1F8[14]->frame_28, 15, 4);
            panel_record_start_transition(task->data_24->widgets_1F8[12]->frame_28, 6, 5, lbl_8034B7D8);
            panel_record_set_animation_state(task->data_24->widgets_1F8[12]->frame_28, 15, 0);
            panel_record_start_transition(task->data_24->widgets_1F8[18]->frame_28, 6, 5, lbl_8034B7D8);
            panel_record_set_animation_state(task->data_24->widgets_1F8[18]->frame_28, 15, 6);
            shop_open_compare(task);
            task->data_24->state_03 = 0xB;
            break;
        case 1:
        case 2:
            shop_show_windows(task);
            task->data_24->widgets_1F8[12] = shop_item_count_line_create(task);
            task->data_24->widgets_1F8[18] = shop_selection_panel_create(task);
            i = 0;
            usable = 0;
            task->data_24->changed_0C[0] = task->data_24->changed_0C[1] =
                task->data_24->changed_0C[2] = task->data_24->changed_0C[3] = 0;
            for (; i < task->data_24->member_count_0B; i++) {
                if (shop_row_has_equipped(task->data_24->item_06, task->data_24->members_10[i]) != 0) {
                    value = lbl_8034B7F4;
                    usable++;
                } else {
                    value = lbl_8034B7F8;
                }
                shop_preview_member_equipment(task->data_24->item_06, task->data_24->members_10[i]);
                task->data_24->widgets_1F8[shop_member_panel_slots[i].widget_00] = shop_create_member_status_panel_alpha(task, i, task->data_24->members_10[i], value);
                panel_record_start_transition(task->data_24->widgets_1F8[shop_member_panel_slots[i].widget_00]->frame_28, 6, 4, shop_member_panel_slots[i].open_x_04);
                panel_record_set_animation_state(task->data_24->widgets_1F8[shop_member_panel_slots[i].widget_00]->frame_28, 15, i * 2 + 2);
            }
            if (usable == task->data_24->member_count_0B) {
                i = 0;
                task->data_24->member_0A = 4;
            } else {
                for (i = 0; i < task->data_24->member_count_0B; i++) {
                    if (shop_row_has_equipped(task->data_24->item_06, task->data_24->members_10[i]) == 0) {
                        break;
                    }
                }
                task->data_24->member_0A = i;
            }
            task->data_24->widgets_1F8[10] = shop_equipment_comparison_create(task, 0, task->data_24->members_10[i]);
            task->data_24->widgets_1F8[11] = shop_equipment_comparison_create(task, 1, task->data_24->members_10[i]);
            member = task->data_24->member_count_0B * 2 + 2;
            panel_record_start_transition(task->data_24->widgets_1F8[12]->frame_28, 6, 5, lbl_8034B7D8);
            panel_record_set_animation_state(task->data_24->widgets_1F8[12]->frame_28, 15, 0);
            panel_record_start_transition(task->data_24->widgets_1F8[18]->frame_28, 6, 5, lbl_8034B7D8);
            panel_record_set_animation_state(task->data_24->widgets_1F8[18]->frame_28, 15, member);
            shop_open_compare(task);
            task->data_24->state_03 = 0xF;
            break;
        case 5:
            task->data_24->ship_37 = 0;
            task->data_24->member_0A = 0;
            task->data_24->changed_0C[0] = task->data_24->changed_0C[1] =
                task->data_24->changed_0C[2] = task->data_24->changed_0C[3] = 0;
            task->data_24->widgets_1F8[10] =
                shop_equipment_comparison_create(task, 2, ship_cannon_slot_kind((s16)task->data_24->item_06));
            task->data_24->widgets_1F8[11] =
                shop_equipment_comparison_create(task, 3, ship_cannon_slot_kind((s16)task->data_24->item_06));
            task->data_24->stats_14[0][0] = shop_screen_task->table_24->ship_D8[0][0];
            task->data_24->stats_14[0][1] = shop_screen_task->table_24->ship_D8[1][0];
            task->data_24->stats_14[0][2] = shop_screen_task->table_24->ship_D8[2][0];
            task->data_24->stats_14[0][3] = shop_screen_task->table_24->ship_D8[3][0];
            shop_preview_ship_part(task->data_24->item_06, 0);
            shop_preview_ship_part(task->data_24->item_06, 1);
            shop_preview_ship_part(task->data_24->item_06, 2);
            shop_preview_ship_part(task->data_24->item_06, 3);
            for (i = 0; i < 4; i++) {
                if (game_progress.ship_items_158A[i] == task->data_24->item_06) {
                    value = lbl_8034B7F4;
                } else {
                    value = lbl_8034B7F8;
                }
                task->data_24->widgets_1F8[shop_member_panel_slots[i].widget_00] = shop_titled_mode_box_create(task, i, 0, value);
                panel_record_start_transition(task->data_24->widgets_1F8[shop_member_panel_slots[i].widget_00]->frame_28, 6, 4, shop_member_panel_slots[i].open_x_04);
                panel_record_set_animation_state(task->data_24->widgets_1F8[shop_member_panel_slots[i].widget_00]->frame_28, 15, i * 2 + 2);
            }
            goto open_ship;
        case 6:
            task->data_24->member_0A = 0;
            task->data_24->ship_37 = 1;
            task->data_24->changed_0C[0] = task->data_24->changed_0C[1] =
                task->data_24->changed_0C[2] = task->data_24->changed_0C[3] = 0;
            task->data_24->widgets_1F8[10] = shop_equipment_comparison_create(task, 4, 0);
            task->data_24->widgets_1F8[11] = shop_equipment_comparison_create(task, 5, 0);
            task->data_24->stats_14[0][0] = shop_screen_task->table_24->ship_D8[5][0];
            task->data_24->stats_14[0][1] = shop_screen_task->table_24->ship_D8[5][1];
            task->data_24->stats_14[0][2] = shop_screen_task->table_24->ship_D8[5][2];
            shop_preview_ship_part(task->data_24->item_06, 0);
            shop_preview_ship_part(task->data_24->item_06, 1);
            shop_preview_ship_part(task->data_24->item_06, 2);
            for (i = 0; i < 3; i++) {
                if (game_progress.ship_parts_1580[i] == task->data_24->item_06) {
                    value = lbl_8034B7F4;
                } else {
                    value = lbl_8034B7F8;
                }
                task->data_24->widgets_1F8[shop_member_panel_slots[i].widget_00] = shop_titled_mode_box_create(task, i, 1, value);
                panel_record_start_transition(task->data_24->widgets_1F8[shop_member_panel_slots[i].widget_00]->frame_28, 6, 4, shop_member_panel_slots[i].open_x_04);
                panel_record_set_animation_state(task->data_24->widgets_1F8[shop_member_panel_slots[i].widget_00]->frame_28, 15, i * 2 + 2);
            }
        open_ship:
            shop_show_windows(task);
            task->data_24->widgets_1F8[12] = shop_item_count_line_create(task);
            task->data_24->widgets_1F8[18] = shop_selection_panel_create(task);
            panel_record_start_transition(task->data_24->widgets_1F8[12]->frame_28, 6, 5, lbl_8034B7D8);
            panel_record_set_animation_state(task->data_24->widgets_1F8[12]->frame_28, 15, 0);
            panel_record_start_transition(task->data_24->widgets_1F8[18]->frame_28, 6, 5, lbl_8034B7D8);
            panel_record_set_animation_state(task->data_24->widgets_1F8[18]->frame_28, 15, (u8)(i * 2 + 2));
            shop_open_compare(task);
            task->data_24->state_03 = 0x13;
            break;
        case 3:
        case 4:
        case 7:
            task->data_24->member_0A = 0;
            task->data_24->state_03 = 10;
            break;
        }
        if ((pad_record_table[0]->buttons_08 & 0x100) != 0) {
            shop_release_child_visuals(task);
        }
        break;

    case 10:
        task->data_24->state_03 = 9;
        goto close_quantity;

    case 9:
        if (menu_input_fires(0, 1) != 0 || (pad_record_table[0]->buttons_08 & 0x200) != 0) {
            shop_release_child_visuals(task);
        reopen_list:
            *task->data_24->widgets_1F8[2]->visible_24 = 1;
            shop_return_to_list(task);
        } else if (panel_record_is_animating(task->data_24->widgets_1F8[2]->frame_28) == 0 &&
                   panel_record_is_animating(task->data_24->widgets_1F8[9]->frame_28) == 0) {
            goto reopen_list;
        }
        break;

    case 11:
        if (panel_record_is_animating(task->data_24->widgets_1F8[18]->frame_28) == 0 &&
            panel_record_is_animating(task->data_24->widgets_1F8[11]->frame_2C) == 0) {
            task->data_24->state_03 = 0xC;
            if (shop_check_party_members(task) != 0) {
                task->data_24->member_0A = 4;
            }
        } else if ((pad_record_table[0]->buttons_08 & 0x100) != 0) {
            shop_release_child_visuals(task);
            task->data_24->state_03 = 0xC;
            if (shop_check_party_members(task) != 0) {
                task->data_24->member_0A = 4;
            }
        }
        break;

    case 12:
        if ((pad_record_table[0]->buttons_08 & 0x200) != 0) {
            if (task->data_24->member_0A != 4) {
                task->data_24->widgets_1F8[14]->scroll_38->arrows_0A = 1;
                task->data_24->changed_0C[task->data_24->members_10[0]] = 0;
                shop_screen_task->status_28[task->data_24->members_10[0]].accessory_6C = -1;
                shop_row_equip_item(task->data_24->stats_14[0][0], task->data_24->members_10[0]);
                shop_row_set_weapon_element(task->data_24->members_10[0], task->data_24->accessory_34);
                shop_init_entry_table();
                shop_store_item_free_count(task->data_24->item_06);
                shop_check_party_members(task);
            }
        } else if ((pad_record_table[0]->buttons_08 & 0x100) != 0) {
            switch (task->data_24->member_0A) {
            case 0:
            case 1:
            case 2:
            case 3:
                if (task->data_24->usable_09 != 0 &&
                    task->data_24->widgets_1F8[14]->scroll_38->arrows_0A != 0) {
                    shop_row_equip_item(task->data_24->item_06, task->data_24->members_10[0]);
                    if (moon_stones_owned_mask() != 0) {
                        shop_row_set_weapon_element(task->data_24->members_10[0],
                                    task->data_24->widgets_1F8[14]->cursor_30->page_18);
                        shop_screen_task->status_28[task->data_24->members_10[0]].accessory_6C =
                            task->data_24->widgets_1F8[14]->cursor_30->page_18;
                        task->data_24->changed_0C[task->data_24->members_10[0]] = 1;
                    } else {
                        shop_row_set_weapon_element(task->data_24->members_10[0], task->data_24->accessory_34);
                        shop_screen_task->status_28[task->data_24->members_10[0]].accessory_6C =
                            task->data_24->accessory_34;
                        task->data_24->changed_0C[task->data_24->members_10[0]] = 1;
                    }
                    shop_init_entry_table();
                    shop_store_item_free_count(task->data_24->item_06);
                    if (shop_check_party_members(task) != 0) {
                        task->data_24->member_0A = 4;
                    }
                    menu_sound_play_replacing(0x16);
                    SHOP_HIGHLIGHT(task);
                    task->data_24->widgets_1F8[14]->scroll_38->arrows_0A = 0;
                } else {
                    menu_sound_play_replacing(3);
                }
                break;
            case 4:
                menu_sound_play_replacing(2);
                panel_record_start_transition(task->data_24->widgets_1F8[13]->frame_28, 6, 5, lbl_8034B7FC);
                panel_record_set_animation_state(task->data_24->widgets_1F8[13]->frame_28, 15, 4);
                panel_record_start_transition(task->data_24->widgets_1F8[14]->frame_28, 6, 5, lbl_8034B7FC);
                panel_record_set_animation_state(task->data_24->widgets_1F8[14]->frame_28, 15, 2);
                panel_record_start_transition(task->data_24->widgets_1F8[12]->frame_28, 6, 5, lbl_8034B7FC);
                panel_record_set_animation_state(task->data_24->widgets_1F8[12]->frame_28, 15, 6);
                panel_record_start_transition(task->data_24->widgets_1F8[18]->frame_28, 6, 5, lbl_8034B7FC);
                panel_record_set_animation_state(task->data_24->widgets_1F8[18]->frame_28, 15, 0);
                shop_close_compare(task);
                task->data_24->state_03 = 0xE;
                break;
            }
        } else if (shop_move_five_way_selector(task) == 0) {
            if (menu_input_fires(0, 6) != 0) {
                if (task->data_24->member_0A == 0 &&
                    task->data_24->widgets_1F8[14]->scroll_38->arrows_0A != 0 &&
                    task->data_24->stats_14[0][0] ==
                        shop_screen_task->table_24->members_3C[task->data_24->members_10[0]].stats_06[0]) {
                    before = task->data_24->widgets_1F8[14]->cursor_30->page_18;
                    task->data_24->widgets_1F8[14]->cursor_30->page_18 = shop_moon_stone_step(-1, before);
                    if (before != task->data_24->widgets_1F8[14]->cursor_30->page_18) {
                        menu_sound_play(0);
                    }
                }
            } else if (menu_input_fires(0, 7) != 0) {
                if (task->data_24->member_0A == 0 &&
                    task->data_24->widgets_1F8[14]->scroll_38->arrows_0A != 0 &&
                    task->data_24->stats_14[0][0] ==
                        shop_screen_task->table_24->members_3C[task->data_24->members_10[0]].stats_06[0]) {
                    before = task->data_24->widgets_1F8[14]->cursor_30->page_18;
                    task->data_24->widgets_1F8[14]->cursor_30->page_18 = shop_moon_stone_step(1, before);
                    if (before != task->data_24->widgets_1F8[14]->cursor_30->page_18) {
                        menu_sound_play(0);
                    }
                }
            }
        }
        break;

    case 14:
        if (menu_input_fires(0, 1) != 0 || (pad_record_table[0]->buttons_08 & 0x100) != 0) {
            shop_release_child_visuals(task);
            shop_release_child_task_slot(task, 12);
            shop_release_child_task_slot(task, 18);
            shop_release_child_task_slot(task, 10);
            shop_release_child_task_slot(task, 11);
            shop_release_child_task_slot(task, 13);
            shop_release_child_task_slot(task, 14);
            shop_reset_party_select_children(task);
            shop_release_child_visuals(task);
            shop_return_to_list(task);
        } else {
            if (panel_record_is_animating(task->data_24->widgets_1F8[10]->frame_28) == 0) {
                shop_release_child_task_slot(task, 12);
                shop_release_child_task_slot(task, 18);
                shop_release_child_task_slot(task, 10);
                shop_release_child_task_slot(task, 11);
                shop_release_child_task_slot(task, 13);
                shop_release_child_task_slot(task, 14);
                shop_reset_party_select_children(task);
                task->data_24->state_03 = 0x17;
            }
        }
        break;

    case 15:
        if (panel_record_is_animating(task->data_24->widgets_1F8[18]->frame_28) == 0 &&
            panel_record_is_animating(task->data_24->widgets_1F8[11]->frame_2C) == 0) {
            task->data_24->state_03 = 0x10;
        } else if ((pad_record_table[0]->buttons_08 & 0x100) != 0) {
            shop_release_child_visuals(task);
            task->data_24->state_03 = 0x10;
        }
        break;

    case 16:
        if ((pad_record_table[0]->buttons_08 & 0x200) != 0) {
            if (task->data_24->member_0A == 4) {
                break;
            }
            switch (item_category(task->data_24->item_06)) {
            case 1:
                if (task->data_24->item_06 ==
                    task->data_24->stats_14[task->data_24->members_10[task->data_24->member_0A]][1]) {
                    break;
                }
                task->data_24->changed_0C[task->data_24->members_10[task->data_24->member_0A]] = 0;
                party_member_set_armor(shop_screen_task->table_24
                                ->members_3C[task->data_24->members_10[task->data_24->member_0A]]
                                .id_00,
                            task->data_24->stats_14[task->data_24->members_10[task->data_24->member_0A]][1]);
                goto refresh_members;
            case 2:
                if (task->data_24->item_06 ==
                    task->data_24->stats_14[task->data_24->members_10[task->data_24->member_0A]][2]) {
                    break;
                }
                task->data_24->changed_0C[task->data_24->members_10[task->data_24->member_0A]] = 0;
                party_member_set_accessory(shop_screen_task->table_24
                                ->members_3C[task->data_24->members_10[task->data_24->member_0A]]
                                .id_00,
                            task->data_24->stats_14[task->data_24->members_10[task->data_24->member_0A]][2]);
            refresh_members:
                shop_init_entry_table();
                shop_store_item_free_count(task->data_24->item_06);
                if (shop_check_party_members(task) != 0) {
                    task->data_24->member_0A = 4;
                }
                shop_check_party_members(task);
                break;
            }
        } else if ((pad_record_table[0]->buttons_08 & 0x100) != 0) {
            switch (task->data_24->member_0A) {
            case 0:
            case 1:
            case 2:
            case 3:
                if (task->data_24->usable_09 != 0 &&
                    shop_row_has_equipped(task->data_24->item_06,
                                task->data_24->members_10[task->data_24->member_0A]) == 0) {
                    task->data_24->changed_0C[task->data_24->members_10[task->data_24->member_0A]] = 1;
                    shop_row_equip_item(task->data_24->item_06,
                                task->data_24->members_10[task->data_24->member_0A]);
                    menu_sound_play_replacing(0x16);
                    goto refresh_members;
                } else {
                    menu_sound_play_replacing(3);
                }
                break;
            case 4:
                menu_sound_play_replacing(2);
                shop_check_party_members(task);
                for (k = 0, subcode = task->data_24->member_count_0B * 2;
                     k < (count = task->data_24->member_count_0B); k++, subcode -= 2) {
                    panel_record_start_transition(task->data_24->widgets_1F8[shop_member_panel_slots[k].widget_00]->frame_28, 6, 5, shop_member_panel_slots[k].close_x_08);
                    panel_record_set_animation_state(task->data_24->widgets_1F8[shop_member_panel_slots[k].widget_00]->frame_28, 15, subcode);
                }
                panel_record_start_transition(task->data_24->widgets_1F8[12]->frame_28, 6, 5, lbl_8034B7FC);
                panel_record_set_animation_state(task->data_24->widgets_1F8[12]->frame_28, 15, (u8)(count * 2 + 2));
                panel_record_start_transition(task->data_24->widgets_1F8[18]->frame_28, 6, 5, lbl_8034B7FC);
                panel_record_set_animation_state(task->data_24->widgets_1F8[18]->frame_28, 15, 0);
                shop_close_compare(task);
                task->data_24->state_03 = 0x11;
                break;
            }
        } else if (shop_move_five_way_selector(task) != 0) {
            if (task->data_24->member_0A != 4) {
                selected = task->data_24->members_10[task->data_24->member_0A];
                if (selected != -1) {
                    task->data_24->widgets_1F8[11]->frame_28->highlight_56 = selected;
                    task->data_24->widgets_1F8[10]->frame_28->highlight_56 = selected;
                }
            }
        }
        break;

    case 17:
        if (menu_input_fires(0, 1) != 0 || (pad_record_table[0]->buttons_08 & 0x100) != 0) {
            shop_release_child_visuals(task);
            shop_release_child_task_slot(task, 12);
            shop_release_child_task_slot(task, 18);
            shop_release_child_task_slot(task, 10);
            shop_release_child_task_slot(task, 11);
            for (i = 0; i < 4; i++) {
                shop_release_child_task_slot(task, i + 14);
            }
            shop_reset_party_select_children(task);
            shop_release_child_visuals(task);
            shop_return_to_list(task);
        } else {
            if (panel_record_is_animating(task->data_24->widgets_1F8[12]->frame_28) == 0) {
                shop_release_child_task_slot(task, 12);
                shop_release_child_task_slot(task, 18);
                shop_release_child_task_slot(task, 10);
                shop_release_child_task_slot(task, 11);
                for (i = 0; i < 4; i++) {
                    shop_release_child_task_slot(task, i + 14);
                }
                shop_reset_party_select_children(task);
                shop_return_to_list(task);
            }
        }
        break;

    case 18:
        task->data_24->state_03 = 0x12;
        break;

    case 19:
        shop_store_item_free_count(task->data_24->item_06);
        if (panel_record_is_animating(task->data_24->widgets_1F8[18]->frame_28) == 0 &&
            panel_record_is_animating(task->data_24->widgets_1F8[11]->frame_2C) == 0) {
            task->data_24->state_03 = 0x14;
            if (shop_check_four_members(task) != 0) {
                task->data_24->member_0A = 4;
            }
            shop_check_four_members(task);
            SHOP_HIGHLIGHT(task);
        } else if ((pad_record_table[0]->buttons_08 & 0x100) != 0) {
            shop_release_child_visuals(task);
            task->data_24->state_03 = 0x14;
            if (shop_check_four_members(task) != 0) {
                task->data_24->member_0A = 4;
            }
            shop_check_four_members(task);
            SHOP_HIGHLIGHT(task);
        }
        break;

    case 20:
        if (menu_input_fires(0, 1) != 0) {
            index = shop_selected_member(task);
            if (index < 4 && task->data_24->changed_0C[index] != 0) {
                if (task->data_24->ship_37 == 0) {
                    game_progress.ship_parts_1580[index] = task->data_24->stats_14[0][index];
                } else {
                    game_progress.ship_items_158A[index] = task->data_24->stats_14[0][index];
                }
                shop_mark_changed(task, 0);
                ship_stats_selectors_apply_to(party_derived_stats + 0x2DC, &game_progress.ship_1568);
                shop_copy_ship();
                shop_store_item_free_count(task->data_24->item_06);
                shop_check_four_members(task);
                SHOP_HIGHLIGHT(task);
            }
        } else if ((pad_record_table[0]->buttons_08 & 0x100) != 0) {
            switch (task->data_24->member_0A) {
            case 0:
            case 1:
            case 2:
            case 3:
                if (task->data_24->ship_37 == 0) {
                    if (game_progress.ship_parts_1580[task->data_24->member_0A] !=
                            task->data_24->item_06 &&
                        task->data_24->usable_09 != 0) {
                        game_progress.ship_parts_1580[task->data_24->member_0A] =
                            task->data_24->item_06;
                        shop_mark_changed(task, 1);
                        menu_sound_play_replacing(0x16);
                    } else {
                        menu_sound_play_replacing(3);
                        break;
                    }
                } else {
                    if ((game_progress.ship_items_158A[shop_selected_member(task)] == (s16)task->data_24->item_06 ? 1 : 0) == 0 &&
                        task->data_24->usable_09 != 0) {
                        game_progress.ship_items_158A[shop_selected_member(task)] = (s16)task->data_24->item_06;
                        shop_mark_changed(task, 1);
                        menu_sound_play_replacing(0x16);
                    } else {
                        menu_sound_play_replacing(3);
                        break;
                    }
                }
                menu_sound_play_replacing(2);
                ship_stats_selectors_apply_to(party_derived_stats + 0x2DC, &game_progress.ship_1568);
                shop_copy_ship();
                shop_store_item_free_count(task->data_24->item_06);
                if (shop_check_four_members(task) != 0) {
                    task->data_24->member_0A = 4;
                }
                shop_check_four_members(task);
                SHOP_HIGHLIGHT(task);
                break;
            case 4:
                if (task->data_24->ship_37 == 0) {
                    for (subcode = 0, k = 8; subcode < 4; subcode++, k -= 2) {
                        panel_record_start_transition(task->data_24->widgets_1F8[shop_member_panel_slots[subcode].widget_00]->frame_28, 6, 4, shop_member_panel_slots[subcode].close_x_08);
                        panel_record_set_animation_state(task->data_24->widgets_1F8[shop_member_panel_slots[subcode].widget_00]->frame_28, 15, k + 2);
                    }
                    panel_record_start_transition(task->data_24->widgets_1F8[12]->frame_28, 6, 5, lbl_8034B7FC);
                    panel_record_set_animation_state(task->data_24->widgets_1F8[12]->frame_28, 15, 12);
                    panel_record_start_transition(task->data_24->widgets_1F8[18]->frame_28, 6, 5, lbl_8034B7FC);
                    panel_record_set_animation_state(task->data_24->widgets_1F8[18]->frame_28, 15, 0);
                    shop_close_compare(task);
                } else {
                    for (subcode = 0, k = 6; subcode < 3; subcode++, k -= 2) {
                        panel_record_start_transition(task->data_24->widgets_1F8[shop_member_panel_slots[subcode].widget_00]->frame_28, 6, 4, shop_member_panel_slots[subcode].close_x_08);
                        panel_record_set_animation_state(task->data_24->widgets_1F8[shop_member_panel_slots[subcode].widget_00]->frame_28, 15, k + 2);
                    }
                    panel_record_start_transition(task->data_24->widgets_1F8[12]->frame_28, 6, 5, lbl_8034B7FC);
                    panel_record_set_animation_state(task->data_24->widgets_1F8[12]->frame_28, 15, 10);
                    panel_record_start_transition(task->data_24->widgets_1F8[18]->frame_28, 6, 5, lbl_8034B7FC);
                    panel_record_set_animation_state(task->data_24->widgets_1F8[18]->frame_28, 15, 0);
                    shop_close_compare(task);
                }
                task->data_24->state_03 = 0x15;
                menu_sound_play_replacing(2);
                break;
            }
        } else if (menu_input_fires(0, 4) != 0) {
            page = task->data_24->member_0A;
            if (task->data_24->ship_37 == 0) {
                if (task->data_24->member_0A == 0) {
                    task->data_24->member_0A = 4;
                } else {
                    task->data_24->member_0A--;
                }
            } else if (task->data_24->member_0A == 0) {
                task->data_24->member_0A = 4;
            } else if (task->data_24->member_0A == 4) {
                task->data_24->member_0A = 2;
            } else {
                task->data_24->member_0A--;
            }
            member = task->data_24->member_0A;
            if (member != 4) {
                task->data_24->widgets_1F8[11]->frame_28->highlight_56 = member;
                task->data_24->widgets_1F8[10]->frame_28->highlight_56 = member;
            }
            if (page != task->data_24->member_0A) {
                menu_sound_play(4);
            }
            SHOP_HIGHLIGHT(task);
        } else if (menu_input_fires(0, 5) != 0) {
            page = task->data_24->member_0A;
            if (task->data_24->ship_37 == 0) {
                task->data_24->member_0A = page + 1;
                if (task->data_24->member_0A == 5) {
                    task->data_24->member_0A = 0;
                }
            } else {
                task->data_24->member_0A = page + 1;
                if (task->data_24->member_0A == 3) {
                    task->data_24->member_0A = 4;
                } else if (task->data_24->member_0A == 5) {
                    task->data_24->member_0A = 0;
                }
            }
            member = task->data_24->member_0A;
            if (member != 4) {
                task->data_24->widgets_1F8[11]->frame_28->highlight_56 = member;
                task->data_24->widgets_1F8[10]->frame_28->highlight_56 = member;
            }
            SHOP_HIGHLIGHT(task);
            if (page != task->data_24->member_0A) {
                menu_sound_play(4);
            }
        }
        break;

    case 21:
        if (menu_input_fires(0, 1) != 0 || (pad_record_table[0]->buttons_08 & 0x100) != 0) {
            shop_release_child_visuals(task);
        } else if (panel_record_is_animating(task->data_24->widgets_1F8[12]->frame_28) != 0) {
            break;
        }
        shop_release_child_task_slot(task, 12);
        shop_release_child_task_slot(task, 18);
        shop_release_child_task_slot(task, 10);
        shop_release_child_task_slot(task, 11);
        shop_release_child_task_slot(task, 14);
        shop_release_child_task_slot(task, 14);
        shop_release_child_task_slot(task, 15);
        shop_release_child_task_slot(task, 16);
        shop_release_child_task_slot(task, 17);
        shop_reset_party_select_children(task);
        task->data_24->state_03 = 0x17;
        break;

    case 23:
        if (panel_record_is_animating(task->data_24->widgets_1F8[1]->frame_28) == 0) {
            shop_return_to_list(task);
        } else if ((pad_record_table[0]->buttons_08 & 0x100) != 0 || menu_input_fires(0, 1) != 0) {
            shop_release_child_visuals(task);
            shop_return_to_list(task);
        }
        break;

    case 24:
        panel_record_start_two_axis(task->data_24->widgets_1F8[7]->frame_28, 6, -1, lbl_8034B7E8, lbl_8034B7EC);
        panel_record_set_animation_state(task->data_24->widgets_1F8[7]->frame_28, 15, 0);
        panel_record_start_transition(task->data_24->widgets_1F8[8]->frame_28, 6, -1, lbl_8034B7E4);
        panel_record_set_animation_state(task->data_24->widgets_1F8[8]->frame_28, 15, 0);
        panel_record_start_transition(task->data_24->widgets_1F8[9]->frame_28, 6, -1, lbl_8034B7D4);
        panel_record_set_animation_state(task->data_24->widgets_1F8[9]->frame_28, 15, 0);
        panel_record_start_transition(task->data_24->widgets_1F8[9]->frame_2C, 6, -1, lbl_8034B7D4);
        panel_record_set_animation_state(task->data_24->widgets_1F8[9]->frame_2C, 15, 0);
        task->data_24->state_03 = 0x19;
    case 25:
        if (menu_input_fires(0, 1) != 0) {
            shop_release_child_task_slot(task, 7);
            shop_release_child_task_slot(task, 8);
            shop_release_child_task_slot(task, 9);
            shop_release_child_task_slot(task, 2);
            *task->data_24->widgets_1F8[4]->visible_24 = 0;
            *task->data_24->widgets_1F8[5]->visible_24 = 0;
            task->data_24->state_03 = 0x1A;
        } else if (panel_record_is_animating(task->data_24->widgets_1F8[7]->frame_28) == 0) {
            shop_release_child_task_slot(task, 7);
            shop_release_child_task_slot(task, 8);
            shop_release_child_task_slot(task, 9);
            shop_release_child_task_slot(task, 2);
            *task->data_24->widgets_1F8[4]->visible_24 = 0;
            *task->data_24->widgets_1F8[5]->visible_24 = 0;
            task->data_24->state_03 = 0x1A;
        }
        break;

    case 26:
        task->state_19 = 5;
        break;
    }
}
