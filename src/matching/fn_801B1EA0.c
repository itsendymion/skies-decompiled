typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShopDrawItemListPageLayout {
    f32 alpha_00;
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x10];
    f32 offset_x_1C;
    f32 offset_y_20;
    u8 pad_24[0x32];
    u16 hide_56;
} ShopDrawItemListPageLayout;

typedef struct ShopDrawItemListPageCursor {
    u8 pad_00[0x18];
    u16 page_18;
    u8 pad_1A[2];
    u16 kind_1C;
} ShopDrawItemListPageCursor;

typedef struct ShopDrawItemListPageRecord {
    s16 id_00;
    s8 level_02;
} ShopDrawItemListPageRecord;

typedef struct ShopDrawItemListPageGroup {
    u32 count_00;
    ShopDrawItemListPageRecord *records_04[80];
} ShopDrawItemListPageGroup;

typedef struct ShopDrawItemListPageTable {
    ShopDrawItemListPageGroup groups_000[5];
} ShopDrawItemListPageTable;

typedef struct ShopDrawItemListPageOwner {
    u8 pad_00[0x30];
    ShopDrawItemListPageTable *table_30;
} ShopDrawItemListPageOwner;

typedef struct ShopDrawItemListPageTask {
    u8 pad_00[0x28];
    ShopDrawItemListPageLayout *layout_28;
    u8 pad_2C[4];
    ShopDrawItemListPageCursor *cursor_30;
} ShopDrawItemListPageTask;

extern ShopDrawItemListPageOwner *shop_screen_task;
extern void *shop_panel_texts[];
__declspec(section ".sdata2") extern char shop_draw_item_list_page_text[];

extern f32 text_style_get_depth(void);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 color);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_pop(s32 amount);
extern s32 shop_has_items(void);
extern u32 item_sell_price(s32 id);
extern u16 shop_equipped_count(s32 id);
extern void *item_data_row_or_blank(s16 id);
extern void menu_draw_item_icon(ShopDrawItemListPageLayout *layout, f32 *position, s16 id, s32 mode, s32 dx, s16 dy, f32 alpha);
extern void *text_queue_at_position(s32 x, s32 y, void *text);
extern void *text_queue_number(s32 x, s32 y, u32 value, u32 format);

/* Draw up to six entries from the selected menu group, preserving the retail
 * zero-count early return (which bypasses restoration of the drawing state).
 * The per-file processor scheduling option is set per file;
 * it reproduces the label-coordinate schedule without changing this logic. */
void shop_draw_item_list_page(ShopDrawItemListPageTask *task)
{
    u32 shown;
    ShopDrawItemListPageRecord **entry;
    s32 row;
    u32 offset;
    u32 i;
    u32 count;
    s32 remaining;
    u32 known;
    s16 id;
    ShopDrawItemListPageRecord **list;
    ShopDrawItemListPageLayout *layout;
    ShopDrawItemListPageRecord *record;
    u32 rest;
    u32 first;
    f32 saved;
    void *name;
    f32 y;

    saved = text_style_get_depth();
    text_colour_stack_push();
    text_style_set_colour(0xFF201008);
    text_style_set_depth(-27.5f + task->layout_28->alpha_00);
    if (shop_has_items() != 0) {
        switch (task->cursor_30->kind_1C) {
        case 0:
            count = shop_screen_task->table_30->groups_000[3].count_00;
            list = shop_screen_task->table_30->groups_000[3].records_04;
            break;
        case 1:
            count = shop_screen_task->table_30->groups_000[0].count_00;
            list = shop_screen_task->table_30->groups_000[0].records_04;
            break;
        case 2:
            count = shop_screen_task->table_30->groups_000[1].count_00;
            list = shop_screen_task->table_30->groups_000[1].records_04;
            break;
        case 3:
            count = shop_screen_task->table_30->groups_000[2].count_00;
            list = shop_screen_task->table_30->groups_000[2].records_04;
            break;
        case 4:
            count = shop_screen_task->table_30->groups_000[4].count_00;
            list = shop_screen_task->table_30->groups_000[4].records_04;
            break;
        }
        if (count == 0) {
            return;
        }
        rest = count % 6;
        shown = 6;
        first = task->cursor_30->page_18 * 6;
        if (count < (task->cursor_30->page_18 + 1) * 6) {
            shown = rest;
        }
        entry = &list[first];
        i = 0;
        row = 12;
        offset = 0;
        for (; i < shown; row += 24, offset += 24, i++, entry++) {
            text_style_set_depth(-27.5f + task->layout_28->alpha_00 + (f32)i * 5.0f);
            record = *entry;
            id = record->id_00;
            if (id != -1) {
                known = item_sell_price((u16)id);
                remaining = (*entry)->level_02 - shop_equipped_count((*entry)->id_00);
                layout = task->layout_28;
                menu_draw_item_icon(layout, &layout->x_04, id, -1, 16, row, known == 0 ? 0.7f : 1.0f);
                if (known) {
                    text_style_set_colour(0xFF201008);
                } else {
                    text_style_set_colour(0x40201008);
                }
                layout = task->layout_28;
                name = item_data_row_or_blank(id);
                y = 12.0f + (layout->y_08 - layout->offset_y_20);
                text_queue_at_position((s32)(42.0f + (layout->x_04 + layout->offset_x_1C)), (s32)(y + (f32)offset), name);
                if (known) {
                    text_queue_number((s32)(236.0f + task->layout_28->x_04),
                                (s32)(12.0f + task->layout_28->y_08 + (f32)offset), known, 0xC008);
                }
                layout = task->layout_28;
                if (layout->hide_56 == 0) {
                    text_queue_at_position((s32)(336.0f + layout->x_04), (s32)(12.0f + layout->y_08 + (f32)offset), shop_draw_item_list_page_text);
                    text_queue_number((s32)(360.0f + task->layout_28->x_04),
                                (s32)(12.0f + task->layout_28->y_08 + (f32)offset), remaining, 0xC002);
                }
            }
        }
    } else {
        layout = task->layout_28;
        text_queue_at_position((s32)(42.0f + (layout->x_04 + layout->offset_x_1C)),
                    (s32)(12.0f + (layout->y_08 - layout->offset_y_20)), shop_panel_texts[7]);
    }
    text_colour_stack_pop(1);
    text_style_set_depth(saved);
}
