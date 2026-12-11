typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipOptionMenuNavigateRecord {
    u8 pad_00[0x0C];
    u32 buttons_0C;
    u8 pad_10[0x14];
} ShipOptionMenuNavigateRecord;

typedef struct ShipOptionMenuNavigateMenu {
    u8 pad_00[6];
    s8 page_06;
    s8 cursor_07;
    u8 pad_08[2];
    u8 flag_0A;
    u8 pad_0B[5];
    s8 slots_10[6];
    s16 value_16;
} ShipOptionMenuNavigateMenu;

typedef struct ShipOptionMenuNavigateQuery {
    u8 *state;
    s32 enabled;
} ShipOptionMenuNavigateQuery;

extern ShipOptionMenuNavigateRecord lbl_8030A6D4[];
extern s32 active_pad_index;

extern void ship_battle_list_set_highlighted_row(s8 cursor);
extern u8 *ship_party_record(void);
extern s32 ship_option_page_collect(s8 *slots, s32 page);
extern void ship_option_page_publish(s32 value, s32 page, s8 *slots);
extern void ship_name_caption_set_hidden(s32 value);
extern u8 *sound_effect_play(s32 priority, s8 index, s8 variant);

static inline s32 fn_801370B0_item_enabled(s32 index)
{
    ShipOptionMenuNavigateQuery query;
    s32 valid;

    query.enabled = 0;
    query.state = ship_party_record() + 0x238;
    if (query.state != 0) {
        valid = 0;
        if (index >= 0 && index < 0x16) {
            valid = 1;
        }
        if (valid != 0) {
            query.enabled = ((*(u32 *)(query.state + 0x58) & (1 << index)) != 0);
        }
    }
    return query.enabled;
}

static inline s32 wrap_slot(s32 cursor)
{
    if (cursor < 0) {
        cursor = 5;
    }
    if (cursor > 5) {
        cursor = 0;
    }
    return cursor;
}

static inline s32 find_slot(ShipOptionMenuNavigateMenu *menu, s32 cursor, s32 step)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (menu->slots_10[cursor] >= 0) {
            break;
        }
        cursor = wrap_slot(cursor + step);
    }
    return cursor;
}

static inline s32 next_cursor(ShipOptionMenuNavigateMenu *menu)
{
    s32 direction;
    s32 cursor;
    s32 step;

    direction = 0;
    cursor = menu->cursor_07;
    if ((lbl_8030A6D4[active_pad_index].buttons_0C & 8) != 0) {
        direction = -1;
    }
    if ((lbl_8030A6D4[active_pad_index].buttons_0C & 4) != 0) {
        direction++;
    }
    cursor = wrap_slot(cursor + direction);
    step = direction > -1 ? direction : -1;
    step = step < 1 ? step : 1;
    if (step != 0) {
        cursor = find_slot(menu, cursor, step);
    }
    return cursor;
}

static inline s32 next_page(ShipOptionMenuNavigateMenu *menu)
{
    s32 direction;
    s32 current;
    s32 count;
    s32 index;
    s32 page;
    s32 pages;
    s32 last;

    direction = 0;
    current = menu->page_06;
    if ((lbl_8030A6D4[active_pad_index].buttons_0C & 1) != 0) {
        direction = -1;
    }
    if ((lbl_8030A6D4[active_pad_index].buttons_0C & 2) != 0) {
        direction++;
    }
    count = 0;
    index = 0;
    page = current + direction;
    pages = 1;
    for (; index < 0x16; index++) {
        if (fn_801370B0_item_enabled(index) != 0) {
            count++;
        }
    }
    if (count != 0) {
        pages = (count + 5) / 6;
    }
    last = pages - 1;
    if (page < 0) {
        page = last;
    }
    if (page > last) {
        page = 0;
    }
    return page;
}

void ship_option_menu_navigate(ShipOptionMenuNavigateMenu *menu)
{
    s32 cursor;
    s32 page;

    if (menu == 0) {
        return;
    }
    cursor = next_cursor(menu);
    ship_battle_list_set_highlighted_row(cursor);
    if (menu->cursor_07 != cursor) {
        if (menu != 0) {
            menu->flag_0A = 0;
        }
        ship_name_caption_set_hidden(1);
        menu->cursor_07 = cursor;
        sound_effect_play(0xF, 1, 0);
        return;
    }
    page = next_page(menu);
    if (menu->page_06 != page) {
        menu->page_06 = page;
        ship_option_page_collect(menu->slots_10, menu->page_06);
        cursor = find_slot(menu, wrap_slot(menu->cursor_07), -1);
        menu->cursor_07 = cursor;
        ship_option_page_publish(menu->value_16, menu->page_06, menu->slots_10);
        if (menu != 0) {
            menu->flag_0A = 0;
        }
        ship_name_caption_set_hidden(1);
        sound_effect_play(0xF, 1, 0);
    }
}
