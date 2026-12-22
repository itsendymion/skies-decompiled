typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Item { s8 stage; u8 reserved; s16 id; s16 order; } Item;
typedef struct List { u8 pad_00[4]; u16 pages; u16 count; Item items[90]; } List;
typedef struct Cursor { u8 pad_00[0x18]; u16 page; u16 slot; } Cursor;
typedef struct PageState { u8 pad_00[10]; u16 enabled; u16 frame; } PageState;
typedef struct Widget {
    u8 pad_00[0x24]; u8 *visible; void *visual; u8 pad_2C[4]; Cursor *cursor;
    u8 pad_34[4]; PageState *page_state;
} Widget;
typedef struct State {
    u8 pad_00[3]; u8 mode; u8 pad_04[2]; u16 selected;
    u8 pad_08[0x2E]; u8 flag_36; u8 pad_37[0xE5];
    u32 pending; u32 preview; u32 limit;
    u8 pad_128[0xD8]; Widget *notice; Widget *first;
    u8 pad_208[4]; Widget *second; u8 pad_210[4];
    Widget *panel; Widget *selector; u8 pad_21C[0x1C]; Widget *detail;
} State;
typedef struct Owner {
    u8 pad_00[0x19]; u8 mode; u8 pad_1A[0xA]; State *state;
    u8 pad_28[4]; List *list;
} Owner;
typedef struct Input { u8 pad_00[8]; u32 buttons; } Input;
typedef struct Rank { u8 pad_00[14]; u8 high; u8 low; u8 pad_10[24]; } Rank;
typedef struct Messages { void *unused; void *available; void *ranked; void *low; } Messages;
extern Input *pad_record_table[];
extern s32 reset_in_progress;
extern u32 event_flag_bits[];
extern u16 shop_number;
extern u8 discovery_price_stage;
extern Rank discovery_entries[];
extern Messages exchange_messages[];
extern u8 game_progress[];
extern const f32 lbl_8034BAF8, lbl_8034BAFC, lbl_8034BB00, lbl_8034BB04;
extern const f32 lbl_8034BB08, lbl_8034BB0C, lbl_8034BB10, lbl_8034BB14;
extern const f32 lbl_8034BB18, lbl_8034BB1C;
extern Widget *shop_text_window_create(Owner *, f32);
extern Widget *discovery_list_window_create(Owner *, u16);
extern Widget *shop_price_panel_create(Owner *, u16);
extern Widget *shop_label_window_create(Owner *);
extern void *arena_allocate_counted_flagged_list0(s32, u32);
extern void arena_free_list0_clone(void *);
extern s32 discovery_list_build_sorted(Owner *, Item *, s32, s32);
extern void panel_record_start_two_axis(void *, u16, u16, f32, f32);
/* Retail passes a full signed target word; the callee stores its low half. */
extern void panel_record_start_transition(void *, u16, s32, f32);
extern void panel_record_set_animation_state(void *, s16, s16);
extern s32 panel_record_is_animating(void *);
extern void shop_release_child_visuals(Owner *);
extern s32 menu_input_fires(s32, s32);
extern void *menu_sound_play(s16);
extern void menu_sound_play_replacing(s16);
extern s32 discovery_entry_text(u16, u16);
extern void shop_counter_set_step(Owner *);
extern void list_cursor_reset_display_position(Widget *);
extern void shop_pay_out_pending_gold(Owner *);
extern void shop_set_description_text(void *);
extern void menu_draw_cursor_triangle(Widget *);
extern void shop_release_child_task_slot(Owner *, u16);

static inline Item *selected_item(Owner *owner, u8 page, u8 slot) {
    return &owner->list->items[slot + page * 6];
}
static inline s16 item_id(Owner *owner, u8 page, u8 slot) {
    return owner->list->items[slot + page * 6].id;
}
static inline s32 flag(u32 bit) {
    s32 active = event_flag_bits[bit >> 5] & (1 << (bit & 0x1F));
    return (u32)(-active | active) >> 31;
}
static inline s32 rank(s16 id) {
    u8 level = discovery_price_stage;
    s8 result;
    if (id == -1) return -1;
    if (level >= 0x18) return -1;
    result = 0;
    if (level >= discovery_entries[id].high) result = 2;
    else if (level >= discovery_entries[id].low) result = 1;
    return result;
}
static inline void *message(s16 id) {
    s8 level;
    if (id == -1) return 0;
    if (flag(id + 0xC62)) return 0;
    if (flag(id + 0xBAE)) return exchange_messages[shop_number].available;
    level = rank(id);
    switch (level) {
    case 0: return exchange_messages[shop_number].low;
    case 1: return exchange_messages[shop_number].ranked;
    case 2: return exchange_messages[shop_number].ranked;
    }
    return 0;
}
static inline void rebuild(Owner *owner) {
    Item *temporary = arena_allocate_counted_flagged_list0(1, 0x21C);
    s32 i;
    s32 count;
    for (i = 0; i < 90; i++) {
        temporary[i].id = owner->list->items[i].id = -1;
        temporary[i].stage = owner->list->items[i].stage = -1;
        temporary[i].reserved = owner->list->items[i].reserved = 0;
        temporary[i].order = owner->list->items[i].order = 0;
    }
    count = discovery_list_build_sorted(owner, temporary, 0, 0);
    owner->list->count = count;
    owner->list->pages = count / 6 + (count % 6 != 0);
    arena_free_list0_clone(temporary);
}
#define S (owner->state)
#define BUTTONS (pad_record_table[0]->buttons)
void shop_item_exchange_menu(Owner *owner) {
    Item *item;
    s32 i;
    u32 bit;
    if (reset_in_progress != 0) S->mode = 10;
    switch (S->mode) {
    case 0:
        S->flag_36 = 0;
        *S->first->visible = 1;
        *S->second->visible = 1;
        S->panel = shop_text_window_create(owner, lbl_8034BAF8);
        S->selector = discovery_list_window_create(owner, 1);
        S->notice = shop_price_panel_create(owner, 1);
        S->detail = shop_label_window_create(owner);
        rebuild(owner);
        S->selector->page_state->enabled = owner->list->pages > 1;
        panel_record_start_two_axis(S->panel->visual, 6, 4, lbl_8034BAFC, lbl_8034BB00);
        panel_record_set_animation_state(S->panel->visual, 15, 0);
        panel_record_start_transition(S->selector->visual, 6, -1, lbl_8034BB04);
        panel_record_set_animation_state(S->selector->visual, 15, 2);
        S->mode = 1;
        break;
    case 1:
        if (panel_record_is_animating(S->panel->visual) != 0 || panel_record_is_animating(S->selector->visual) != 0) {
            if (!(BUTTONS & 0x100)) break;
            shop_release_child_visuals(owner);
        }
        S->mode = 2;
        break;
    case 2: {
        s32 page;
        s32 slot;
        Widget *widget;
        widget = S->selector;
        page = S->selector->cursor->page;
        slot = S->selector->cursor->slot;
        if (BUTTONS & 0x200) {
close:
        S->mode = 9;
        panel_record_start_two_axis(S->panel->visual, 6, 5, lbl_8034BB08, lbl_8034BB0C);
        panel_record_set_animation_state(S->panel->visual, 15, 0);
        panel_record_start_transition(S->selector->visual, 6, -1, lbl_8034BB10);
        panel_record_set_animation_state(S->selector->visual, 15, 0);
        panel_record_start_transition(S->detail->visual, 6, -1, lbl_8034BB14);
        panel_record_set_animation_state(S->detail->visual, 15, 6);
        break;
        }
        if (BUTTONS & 0x100) {
            if (owner->list->count == 0) goto close;
            item = selected_item(owner, page, slot);
            S->pending = discovery_entry_text(item->id, 1);
            S->preview = *(u32 *)(game_progress + 0x34C) + S->pending;
            /* Retail compares 99,999,999 but stores 999,999,999. */
            if (S->preview >= 99999999U) S->preview = 999999999U;
            S->selected = item->id;
            shop_counter_set_step(owner);
            *S->notice->visible = 0;
            panel_record_start_transition(S->notice->visual, 6, 4, lbl_8034BB18);
            panel_record_set_animation_state(S->notice->visual, 15, 1);
            S->mode = 3;
            menu_sound_play_replacing(2);
            S->selector->page_state->enabled = 0;
            break;
        }
        if (menu_input_fires(0, 4)) {
            if (owner->list->count == 0) break;
            if (widget->cursor->slot == 0) {
                widget->cursor->slot = 5;
                for (i = 0; i < 6 - widget->cursor->slot; i++) {
                    if (selected_item(owner, widget->cursor->page, widget->cursor->slot)->id != -1) break;
                    widget->cursor->slot--;
                }
            } else widget->cursor->slot--;
        } else if (menu_input_fires(0, 5)) {
            if (owner->list->count == 0) break;
            widget->cursor->slot++;
            if (widget->cursor->slot == 6) widget->cursor->slot = 0;
            if (item_id(owner, widget->cursor->page, widget->cursor->slot) == -1) widget->cursor->slot = 0;
        } else {
            if (menu_input_fires(0, 6)) {
                if (owner->list->count == 0) break;
                if (widget->cursor->page == 0) widget->cursor->page = owner->list->pages;
                widget->cursor->page--;
                if (page != widget->cursor->page) S->selector->page_state->frame = 0;
            } else if (menu_input_fires(0, 7)) {
                if (owner->list->count == 0) break;
                widget->cursor->page++;
                if (widget->cursor->page == owner->list->pages) widget->cursor->page = 0;
                if (page != widget->cursor->page) S->selector->page_state->frame = 0;
            } else break;
            if (item_id(owner, widget->cursor->page, widget->cursor->slot) == -1) {
                for (i = 0; i < 6 - widget->cursor->slot; i++) {
                    if (selected_item(owner, widget->cursor->page, widget->cursor->slot)->id != -1) break;
                    widget->cursor->slot--;
                }
            }
        }
        list_cursor_reset_display_position(widget);
        {
            u16 new_page = widget->cursor->page;
            u16 new_slot = widget->cursor->slot;
            if (page != new_page || slot != new_slot) menu_sound_play(4);
        }
        break;
    }
    case 3:
        if (panel_record_is_animating(S->notice->visual) == 0) S->mode = 7;
        else if (BUTTONS & 0x100) {
            shop_release_child_visuals(owner);
            S->mode = 7;
        }
        break;
    case 7:
        if (BUTTONS & 0x100) {
            S->mode = 5;
            menu_sound_play(2);
            menu_sound_play_replacing(25);
            shop_set_description_text(message(S->selected));
        } else if (BUTTONS & 0x200) {
            panel_record_start_transition(S->notice->visual, 6, 5, lbl_8034BB1C);
            panel_record_set_animation_state(S->notice->visual, 15, 0);
            S->mode = 4;
        }
        break;
    case 4:
        if (panel_record_is_animating(S->notice->visual) == 0) {
            S->mode = 2;
            S->selector->page_state->enabled = owner->list->pages > 1;
        } else if (BUTTONS & 0x200) {
            shop_release_child_visuals(owner);
            S->mode = 2;
            S->selector->page_state->enabled = owner->list->pages > 1;
        }
        break;
    case 5:
        shop_pay_out_pending_gold(owner);
        if (S->pending == 0) {
            S->mode = 6;
            menu_sound_play_replacing(24);
        }
        break;
    case 6: {
        u16 slot;
        u16 page;
        if (BUTTONS & 0x100) {
            panel_record_start_transition(S->notice->visual, 6, 4, lbl_8034BB1C);
            panel_record_set_animation_state(S->notice->visual, 15, 0);
            bit = selected_item(owner, S->selector->cursor->page, S->selector->cursor->slot)->id + 0xC62;
            event_flag_bits[bit >> 5] |= 1U << (bit & 31);
            rebuild(owner);
            S->selector->page_state->enabled = owner->list->pages > 1;
            page = S->selector->cursor->page;
            slot = S->selector->cursor->slot;
            if (item_id(owner, page, slot) == -1) {
                if (slot == 0) {
                    if (page != 0) S->selector->cursor->page = page - 1;
                } else S->selector->cursor->slot = slot - 1;
            }
            list_cursor_reset_display_position(S->selector);
            S->limit = 0;
            S->mode = 8;
            shop_set_description_text(0);
        }
        menu_draw_cursor_triangle(S->panel);
        break;
    }
    case 8:
        S->mode = 2;
        break;
    case 9:
        if (BUTTONS & 0x200) {
            shop_release_child_visuals(owner);
            S->mode = 10;
        } else if (panel_record_is_animating(S->panel->visual) == 0) S->mode = 10;
        break;
    case 10:
        shop_release_child_task_slot(owner, 7);
        shop_release_child_task_slot(owner, 8);
        shop_release_child_task_slot(owner, 2);
        shop_release_child_task_slot(owner, 16);
        *S->first->visible = 0;
        *S->second->visible = 0;
        owner->mode = 5;
        break;
    }
}
