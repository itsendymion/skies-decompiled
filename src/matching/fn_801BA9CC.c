typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ShopBuyMenuTaskVisual {
    u8 pad_00[0x04];
    f32 x_04;
    u8 pad_08[0x4E];
    s16 field_56;
} ShopBuyMenuTaskVisual;

typedef struct ShopBuyMenuTaskCursor {
    u8 pad_00[0x18];
    u16 page_18;
    u16 row_1a;
} ShopBuyMenuTaskCursor;

typedef struct ShopBuyMenuTaskExtra {
    u8 pad_00[0x0A];
    u16 field_0a;
    u16 field_0c;
} ShopBuyMenuTaskExtra;

typedef struct ShopBuyMenuTaskObject {
    u8 pad_00[0x24];
    u8 *flag_24;
    ShopBuyMenuTaskVisual *visual_28;
    u8 pad_2c[0x04];
    ShopBuyMenuTaskCursor *cursor_30;
    u8 pad_34[0x04];
    ShopBuyMenuTaskExtra *extra_38;
} ShopBuyMenuTaskObject;

typedef struct ShopBuyMenuTaskState {
    u8 pad_000[0x03];
    u8 mode_03;
    u8 pad_004[0x02];
    u16 id_06;
    u8 pad_008[0x2E];
    u8 tab_36;
    u8 pad_037[0xE5];
    u32 price_11c;
    s32 remaining_120;
    u32 step_124;
    u8 pad_128[0xD0];
    ShopBuyMenuTaskObject *object_1f8;
    u8 pad_1fc[0x04];
    ShopBuyMenuTaskObject *object_200;
    u8 pad_204[0x04];
    ShopBuyMenuTaskObject *object_208;
    ShopBuyMenuTaskObject *object_20c;
    u8 pad_210[0x04];
    ShopBuyMenuTaskObject *object_214;
    ShopBuyMenuTaskObject *object_218;
    u8 pad_21c[0x14];
    ShopBuyMenuTaskObject *object_230;
    ShopBuyMenuTaskObject *object_234;
    ShopBuyMenuTaskObject *object_238;
} ShopBuyMenuTaskState;

typedef struct ShopBuyMenuTaskItem {
    s8 rank_00;
    s8 unavailable_01;
    s16 id_02;
    u8 pad_04[0x02];
} ShopBuyMenuTaskItem;

typedef struct ShopBuyMenuTaskCatalog {
    u8 pad_00[0x04];
    u16 pages_04;
    u16 count_06;
    ShopBuyMenuTaskItem items[1];
} ShopBuyMenuTaskCatalog;

typedef struct ShopBuyMenuTaskRoot {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1a[0x0A];
    ShopBuyMenuTaskState *state_24;
    u8 pad_28[0x04];
    ShopBuyMenuTaskCatalog *catalog_2c;
} ShopBuyMenuTaskRoot;

typedef struct ShopBuyMenuTaskController {
    u8 pad_00[0x08];
    u32 flags_08;
} ShopBuyMenuTaskController;

typedef struct ShopBuyMenuTaskRankEntry {
    u8 pad_00[0x0E];
    u8 threshold_0e;
    u8 threshold_0f;
    u8 pad_10[0x18];
} ShopBuyMenuTaskRankEntry;

/* item_texts: 12-byte text record per catalogue entry (text_08 read by panel_label_draw/fn_8020DA2C). */
typedef struct ShopBuyMenuTaskItemText {
    void *text_00;
    void *text_04;
    void *text_08;
} ShopBuyMenuTaskItemText;

typedef struct ShopBuyMenuTaskGame {
    u8 pad_000[0x34C];
    u32 money_34c;
} ShopBuyMenuTaskGame;

extern s32 reset_in_progress;
extern ShopBuyMenuTaskController *pad_record_table[];
extern u32 event_flag_bits[];
extern ShopBuyMenuTaskRankEntry discovery_entries[];
extern ShopBuyMenuTaskItemText item_texts[];
extern u8 discovery_price_stage;
extern ShopBuyMenuTaskGame game_progress;
extern const f32 lbl_8034BAF8;
extern const f32 lbl_8034BAFC;
extern const f32 lbl_8034BB00;
extern const f32 lbl_8034BB04;
extern const f32 lbl_8034BB08;
extern const f32 lbl_8034BB0C;
extern const f32 lbl_8034BB10;
extern const f32 lbl_8034BB14;
extern const f32 lbl_8034BB18;
extern const f32 lbl_8034BB1C;
extern const f32 lbl_8034BB20;
extern const f32 lbl_8034BB24;

extern void discovery_list_build_sorted_stage(ShopBuyMenuTaskRoot *root, u8 tab);
extern ShopBuyMenuTaskObject *shop_text_window_create(ShopBuyMenuTaskRoot *root, f32 value);
extern ShopBuyMenuTaskObject *discovery_list_window_create(ShopBuyMenuTaskRoot *root, s32 mode);
extern ShopBuyMenuTaskObject *shop_price_panel_create(ShopBuyMenuTaskRoot *root, u16 selector);
extern ShopBuyMenuTaskObject *shop_label_window_create(ShopBuyMenuTaskRoot *root);
extern void panel_record_start_two_axis(ShopBuyMenuTaskVisual *visual, u16 duration, s16 target, f32 x, f32 y);
extern void panel_record_set_animation_state(ShopBuyMenuTaskVisual *visual, u16 duration, u16 selector);
extern void panel_record_start_transition(ShopBuyMenuTaskVisual *visual, u16 duration, s16 target, f32 value);
extern s32 panel_record_is_animating(ShopBuyMenuTaskVisual *visual);
extern void shop_release_child_visuals(ShopBuyMenuTaskRoot *root);
extern void shop_set_description_text(void *value);
extern s32 menu_input_fires(s32 pad, s32 button);
extern void menu_sound_play_replacing(s32 sound);
extern void *menu_sound_play(s32 sound);
extern u32 discovery_entry_text(u16 id, s32 mode);
extern void shop_counter_set_step(ShopBuyMenuTaskRoot *root);
extern void list_cursor_reset_display_position(ShopBuyMenuTaskObject *object);
extern ShopBuyMenuTaskObject *discovery_detail_create_window_task(ShopBuyMenuTaskRoot *root);
extern ShopBuyMenuTaskObject *shop_icon_window_create(ShopBuyMenuTaskRoot *root);
extern void menu_draw_cursor_triangle(ShopBuyMenuTaskObject *object);
extern void shop_release_child_task_slot(ShopBuyMenuTaskRoot *root, s32 index);

static inline s32 fn_801BA9CC_flag(u32 bit)
{
    s32 active = event_flag_bits[bit >> 5] & (1 << (bit & 0x1F));
    return (u32)(-active | active) >> 31;
}

static inline void fn_801BA9CC_set(u32 bit)
{
    event_flag_bits[bit >> 5] |= 1 << (bit & 0x1F);
}

static inline u8 fn_801BA9CC_level(void)
{
    return discovery_price_stage;
}

static inline s32 fn_801BA9CC_rank(s16 id, u8 level)
{
    s8 result;

    if (id == -1) {
        return -1;
    }
    if (level >= 0x18) {
        return -1;
    }
    result = 0;
    if (level >= discovery_entries[id].threshold_0e) {
        result = 2;
    } else if (level >= discovery_entries[id].threshold_0f) {
        result = 1;
    }
    return result;
}

static inline void *fn_801BA9CC_item_text(s16 id)
{
    u8 level;

    if (id == -1) {
        return 0;
    }
    level = fn_801BA9CC_level();
    if (fn_801BA9CC_flag(id + 0xC62)) {
        return item_texts[id].text_00;
    }
    if (fn_801BA9CC_flag(id + 0xC08)) {
        s8 rank;

        rank = fn_801BA9CC_rank(id, level);
        if (rank == 2) {
            return item_texts[id].text_00;
        }
        rank = fn_801BA9CC_rank(id, level);
        if (rank == 1) {
            return item_texts[id].text_04;
        }
    }
    return 0;
}

static inline void fn_801BA9CC_mark_bought(u16 id, u8 level)
{
    s8 rank;

    fn_801BA9CC_set(id + 0xC08);
    rank = fn_801BA9CC_rank(id, level);
    if (rank == 1) {
        fn_801BA9CC_set(id + 0x8A2);
    }
}

static inline s8 fn_801BA9CC_status(s16 id)
{
    if (id == -1) {
        return -1;
    }
    if (fn_801BA9CC_flag(id + 0xBAE)) {
        return 1;
    }
    if (fn_801BA9CC_flag(id + 0xC62)) {
        return 0;
    }
    return -1;
}

static inline void fn_801BA9CC_update_badge(ShopBuyMenuTaskRoot *root, s16 id)
{
    ShopBuyMenuTaskObject *badge = root->state_24->object_238;
    ShopBuyMenuTaskVisual *visual = badge->visual_28;
    s8 status;

    if (lbl_8034BB18 == visual->x_04) {
        status = fn_801BA9CC_status(id);
        if (status == -1) {
            panel_record_start_transition(visual, 3, -1, lbl_8034BB14);
            panel_record_set_animation_state(badge->visual_28, 15, 0);
        } else {
            visual->field_56 = status;
        }
    } else {
        status = fn_801BA9CC_status(id);
        if (status != -1) {
            visual->field_56 = status;
            panel_record_start_transition(badge->visual_28, 3, -1, lbl_8034BB18);
            panel_record_set_animation_state(badge->visual_28, 15, 0);
        }
    }
}

static inline ShopBuyMenuTaskItem *fn_801BA9CC_selected(ShopBuyMenuTaskRoot *root, ShopBuyMenuTaskCursor *cursor)
{
    return &root->catalog_2c->items[(u8)cursor->row_1a + (u8)cursor->page_18 * 6];
}

static inline s32 fn_801BA9CC_selected_id(ShopBuyMenuTaskRoot *root, ShopBuyMenuTaskCursor *cursor)
{
    return root->catalog_2c->items[(u8)cursor->row_1a + (u8)cursor->page_18 * 6].id_02;
}

void shop_buy_menu_task(ShopBuyMenuTaskRoot *root)
{
    ShopBuyMenuTaskObject *list;
    s16 id;

    if (reset_in_progress != 0) {
        root->state_24->mode_03 = 12;
    }
    switch (root->state_24->mode_03) {
    case 0:
        root->state_24->tab_36 = 0;
        discovery_list_build_sorted_stage(root, root->state_24->tab_36);
        *root->state_24->object_208->flag_24 = 1;
        *root->state_24->object_20c->flag_24 = 1;
        root->state_24->object_214 = shop_text_window_create(root, lbl_8034BAF8);
        root->state_24->object_218 = discovery_list_window_create(root, 0);
        root->state_24->object_200 = shop_price_panel_create(root, 0);
        root->state_24->object_238 = shop_label_window_create(root);
        if (root->catalog_2c->count_06 >= 7) {
            root->state_24->object_218->extra_38->field_0a = 1;
        }
        *root->state_24->object_200->flag_24 = 1;
        panel_record_start_two_axis(root->state_24->object_214->visual_28, 6, 4, lbl_8034BAFC, lbl_8034BB00);
        panel_record_set_animation_state(root->state_24->object_214->visual_28, 15, 0);
        panel_record_start_transition(root->state_24->object_218->visual_28, 6, -1, lbl_8034BB04);
        panel_record_set_animation_state(root->state_24->object_218->visual_28, 15, 2);
        root->state_24->mode_03 = 1;
        break;
    case 1:
        if (panel_record_is_animating(root->state_24->object_214->visual_28) != 0 ||
            panel_record_is_animating(root->state_24->object_218->visual_28) != 0) {
            if ((pad_record_table[0]->flags_08 & 0x100) == 0) {
                break;
            }
            shop_release_child_visuals(root);
        }
        root->state_24->mode_03 = 2;
        id = fn_801BA9CC_selected_id(root, root->state_24->object_218->cursor_30);
        shop_set_description_text(fn_801BA9CC_item_text(id));
        fn_801BA9CC_update_badge(root, id);
        break;
    case 2:
        list = root->state_24->object_218;
        if (root->catalog_2c->count_06 == 0) {
            if ((pad_record_table[0]->flags_08 & 0x300) != 0) {
                goto cancel;
            }
            break;
        }
        if ((pad_record_table[0]->flags_08 & 0x200) == 0) {
            goto input;
        }
    cancel:
        root->state_24->mode_03 = 11;
        panel_record_start_two_axis(root->state_24->object_214->visual_28, 6, 5, lbl_8034BB08, lbl_8034BB0C);
        panel_record_set_animation_state(root->state_24->object_214->visual_28, 15, 0);
        panel_record_start_transition(root->state_24->object_218->visual_28, 6, -1, lbl_8034BB10);
        panel_record_set_animation_state(root->state_24->object_218->visual_28, 15, 0);
        panel_record_start_transition(root->state_24->object_238->visual_28, 6, -1, lbl_8034BB14);
        panel_record_set_animation_state(root->state_24->object_238->visual_28, 15, 6);
        break;
    input:
        if ((pad_record_table[0]->flags_08 & 0x100) != 0) {
            ShopBuyMenuTaskItem *item = fn_801BA9CC_selected(root, root->state_24->object_218->cursor_30);

            if (item->unavailable_01 == 0) {
                root->state_24->price_11c = discovery_entry_text(item->id_02, 0);
                if (root->state_24->price_11c == 0) {
                    menu_sound_play_replacing(3);
                    break;
                }
                root->state_24->remaining_120 = game_progress.money_34c - root->state_24->price_11c;
                root->state_24->id_06 = item->id_02;
                shop_counter_set_step(root);
                *root->state_24->object_200->flag_24 = 0;
                panel_record_start_transition(root->state_24->object_200->visual_28, 6, 4, lbl_8034BB18);
                panel_record_set_animation_state(root->state_24->object_200->visual_28, 15, 1);
                root->state_24->mode_03 = 3;
                menu_sound_play_replacing(2);
                root->state_24->object_218->extra_38->field_0a = 0;
            } else {
                menu_sound_play_replacing(3);
            }
            break;
        }
        if (menu_input_fires(0, 4) != 0) {
            ShopBuyMenuTaskCursor *cursor = list->cursor_30;

            if (cursor->row_1a == 0) {
                s32 i;

                cursor->row_1a = 5;
                for (i = 0; i < 6 - list->cursor_30->row_1a; i++) {
                    if (root->catalog_2c->items[(u8)list->cursor_30->row_1a +
                                                (u8)list->cursor_30->page_18 * 6].id_02 != -1) {
                        break;
                    }
                    list->cursor_30->row_1a--;
                }
            } else {
                cursor->row_1a--;
            }
        } else if (menu_input_fires(0, 5) != 0) {
            list->cursor_30->row_1a++;
            if (list->cursor_30->row_1a == 6) {
                list->cursor_30->row_1a = 0;
            }
            if (fn_801BA9CC_selected_id(root, list->cursor_30) == -1) {
                list->cursor_30->row_1a = 0;
            }
        } else {
            s32 page;

            if (menu_input_fires(0, 6) != 0) {
                page = list->cursor_30->page_18;
                if (root->catalog_2c->count_06 <= 6) {
                    break;
                }
                if (list->cursor_30->page_18 == 0) {
                    list->cursor_30->page_18 = root->catalog_2c->pages_04;
                }
                list->cursor_30->page_18--;
                if (page != list->cursor_30->page_18) {
                    root->state_24->object_218->extra_38->field_0c = 0;
                }
            } else if (menu_input_fires(0, 7) != 0) {
                page = list->cursor_30->page_18;
                if (root->catalog_2c->count_06 <= 6) {
                    break;
                }
                list->cursor_30->page_18++;
                if (list->cursor_30->page_18 == root->catalog_2c->pages_04) {
                    list->cursor_30->page_18 = 0;
                }
                if (page != list->cursor_30->page_18) {
                    root->state_24->object_218->extra_38->field_0c = 0;
                }
            } else {
                break;
            }
            if (fn_801BA9CC_selected_id(root, list->cursor_30) == -1) {
                s32 i;

                for (i = 0; i < 6 - list->cursor_30->row_1a; i++) {
                    if (root->catalog_2c->items[(u8)list->cursor_30->row_1a +
                                                (u8)list->cursor_30->page_18 * 6].id_02 != -1) {
                        break;
                    }
                    list->cursor_30->row_1a--;
                }
            }
        }
        list_cursor_reset_display_position(list);
        id = fn_801BA9CC_selected_id(root, list->cursor_30);
        shop_set_description_text(fn_801BA9CC_item_text(id));
        fn_801BA9CC_update_badge(root, id);
        menu_sound_play(4);
        break;
    case 3:
        if (panel_record_is_animating(root->state_24->object_200->visual_28) == 0) {
            root->state_24->mode_03 = 4;
        } else if ((pad_record_table[0]->flags_08 & 0x100) != 0) {
            shop_release_child_visuals(root);
            root->state_24->mode_03 = 4;
        }
        break;
    case 4:
        if ((pad_record_table[0]->flags_08 & 0x100) != 0) {
            root->state_24->mode_03 = 6;
            menu_sound_play(2);
            menu_sound_play_replacing(0x19);
        } else if ((pad_record_table[0]->flags_08 & 0x200) != 0) {
            panel_record_start_transition(root->state_24->object_200->visual_28, 6, 5, lbl_8034BB1C);
            panel_record_set_animation_state(root->state_24->object_200->visual_28, 15, 0);
            root->state_24->mode_03 = 5;
        }
        break;
    case 5:
        if (panel_record_is_animating(root->state_24->object_200->visual_28) == 0) {
            *root->state_24->object_200->flag_24 = 1;
            root->state_24->mode_03 = 2;
            if (root->catalog_2c->count_06 >= 7) {
                root->state_24->object_218->extra_38->field_0a = 1;
            }
        } else if ((pad_record_table[0]->flags_08 & 0x200) != 0) {
            shop_release_child_visuals(root);
            *root->state_24->object_200->flag_24 = 1;
            root->state_24->mode_03 = 2;
            if (root->catalog_2c->count_06 >= 7) {
                root->state_24->object_218->extra_38->field_0a = 1;
            }
        }
        break;
    case 6: {
        ShopBuyMenuTaskState *state = root->state_24;

        if ((pad_record_table[0]->flags_08 & 0x100) != 0) {
            game_progress.money_34c -= state->price_11c;
            state->price_11c = 0;
        } else if (state->price_11c <= state->step_124) {
            game_progress.money_34c -= state->price_11c;
            state->price_11c = 0;
        } else {
            state->price_11c = state->price_11c - state->step_124;
            game_progress.money_34c -= root->state_24->step_124;
        }
        if (root->state_24->price_11c != 0) {
            break;
        }
        root->state_24->mode_03 = 7;
        menu_sound_play_replacing(0x18);
        fn_801BA9CC_mark_bought(root->state_24->id_06, fn_801BA9CC_level());
        discovery_list_build_sorted_stage(root, root->state_24->tab_36);
        list = root->state_24->object_218;
        id = fn_801BA9CC_selected_id(root, list->cursor_30);
        fn_801BA9CC_update_badge(root, id);
        panel_record_start_transition(root->state_24->object_218->visual_28, 6, -1, lbl_8034BB10);
        panel_record_set_animation_state(root->state_24->object_218->visual_28, 15, 0);
        panel_record_start_transition(root->state_24->object_200->visual_28, 6, 4, lbl_8034BB1C);
        panel_record_set_animation_state(root->state_24->object_200->visual_28, 15, 0);
        panel_record_start_transition(root->state_24->object_1f8->visual_28, 6, 4, lbl_8034BB14);
        panel_record_set_animation_state(root->state_24->object_1f8->visual_28, 15, 0);
        root->state_24->object_230 = discovery_detail_create_window_task(root);
        panel_record_start_transition(root->state_24->object_230->visual_28, 6, -1, lbl_8034BB18);
        panel_record_set_animation_state(root->state_24->object_230->visual_28, 15, 0);
        root->state_24->object_234 = shop_icon_window_create(root);
        panel_record_start_transition(root->state_24->object_234->visual_28, 6, -1, lbl_8034BB20);
        panel_record_set_animation_state(root->state_24->object_234->visual_28, 15, 2);
        shop_set_description_text(fn_801BA9CC_item_text(id));
        break;
    }
    case 7:
        if (panel_record_is_animating(root->state_24->object_234->visual_28) == 0 ||
            (pad_record_table[0]->flags_08 & 0x100) != 0) {
            shop_release_child_visuals(root);
            root->state_24->mode_03 = 8;
            *root->state_24->object_200->flag_24 = 1;
        }
        break;
    case 8:
        if ((pad_record_table[0]->flags_08 & 0x100) != 0) {
            panel_record_start_transition(root->state_24->object_218->visual_28, 6, -1, lbl_8034BB04);
            panel_record_set_animation_state(root->state_24->object_218->visual_28, 15, 0);
            panel_record_start_transition(root->state_24->object_1f8->visual_28, 6, 5, lbl_8034BB18);
            panel_record_set_animation_state(root->state_24->object_1f8->visual_28, 15, 0);
            panel_record_start_transition(root->state_24->object_230->visual_28, 6, -1, lbl_8034BB24);
            panel_record_set_animation_state(root->state_24->object_230->visual_28, 5, 2);
            panel_record_start_transition(root->state_24->object_234->visual_28, 6, -1, lbl_8034BB08);
            panel_record_set_animation_state(root->state_24->object_234->visual_28, 15, 0);
            root->state_24->mode_03 = 10;
        }
        menu_draw_cursor_triangle(root->state_24->object_214);
        break;
    case 10:
        if (panel_record_is_animating(root->state_24->object_234->visual_28) != 0) {
            if ((pad_record_table[0]->flags_08 & 0x100) == 0) {
                break;
            }
            shop_release_child_visuals(root);
        }
        shop_release_child_task_slot(root, 14);
        shop_release_child_task_slot(root, 15);
        root->state_24->mode_03 = 2;
        if (root->catalog_2c->count_06 >= 7) {
            root->state_24->object_218->extra_38->field_0a = 1;
        }
        id = fn_801BA9CC_selected_id(root, root->state_24->object_218->cursor_30);
        shop_set_description_text(fn_801BA9CC_item_text(id));
        fn_801BA9CC_update_badge(root, id);
        break;
    case 11:
        if ((pad_record_table[0]->flags_08 & 0x200) != 0) {
            shop_release_child_visuals(root);
            root->state_24->mode_03 = 12;
        } else if (panel_record_is_animating(root->state_24->object_214->visual_28) == 0) {
            root->state_24->mode_03 = 12;
        }
        break;
    case 12:
        shop_release_child_task_slot(root, 7);
        shop_release_child_task_slot(root, 8);
        shop_release_child_task_slot(root, 2);
        shop_release_child_task_slot(root, 16);
        *root->state_24->object_208->flag_24 = 0;
        *root->state_24->object_20c->flag_24 = 0;
        root->state_19 = 5;
        break;
    }
}
