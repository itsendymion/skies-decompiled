typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShopDrawComparisonSlotsPayload {
    u8 pad_00[0x24];
    f32 x_24;
    f32 y_28;
    u8 pad_2C[8];
    f32 alpha_34;
    u8 pad_38[0x1E];
    u16 selector_56;
} ShopDrawComparisonSlotsPayload;

typedef struct ShopDrawComparisonSlotsRow {
    u8 pad_00[8];
    s16 value_08;
    s16 value_0A;
    u8 pad_0C[2];
    s16 value_0E;
    u8 pad_10[4];
    s16 value_14;
    u8 pad_16[0x92];
} ShopDrawComparisonSlotsRow;

typedef struct ShopDrawComparisonSlotsTask {
    u8 pad_00[0x24];
    u8 *data_24;
    u8 *rows_28;
} ShopDrawComparisonSlotsTask;

typedef struct ShopDrawComparisonSlotsOwner {
    u8 pad_00[0x28];
    ShopDrawComparisonSlotsPayload *payload_28;
} ShopDrawComparisonSlotsOwner;

extern ShopDrawComparisonSlotsTask *shop_screen_task;
extern void *shop_panel_texts[];
extern const s16 ship_item_stat_offsets[];
extern const f32 lbl_8034B904;
extern const f32 lbl_8034B9D8;
extern const f32 lbl_8034B9E8;

extern void shop_preview_ship_part(s16 selector, u16 index);
extern void text_style_set_colour(u32 color);
extern void text_queue_at_position(s32 x, s32 y, void *text);
extern void text_queue_number(short x, s32 y, s32 value, s32 format);
extern void *item_data_row(s16 id);
extern void menu_draw_item_icon(ShopDrawComparisonSlotsPayload *payload, f32 *position, s16 id, s32 arg3, s32 arg4, s16 arg5, f32 alpha);

/* IDs occupy the first short of each ten-byte row in the current task. */
static inline s16 get_id(s32 index)
{
    return ((s16 *)shop_screen_task->data_24)[index];
}

static inline void draw_values(ShopDrawComparisonSlotsPayload *p, s32 i)
{
    s16 x;
    s32 y;
    ShopDrawComparisonSlotsRow *row;

    x = p->x_24;
    y = (s32)(lbl_8034B9D8 + p->y_28 + (f32)(i * 24));
    row = (ShopDrawComparisonSlotsRow *)(shop_screen_task->rows_28 + i * 0xA8 + 0x2E8);
    text_queue_number((s16)(x + ship_item_stat_offsets[0]), y, row->value_08, 0xC004);
    text_queue_number((s16)(x + ship_item_stat_offsets[1]), y, row->value_0A, 0xC004);
    text_queue_number((s16)(x + ship_item_stat_offsets[2]), y, row->value_0E, 0xC004);
    text_queue_number((s16)(x + ship_item_stat_offsets[3]), y, row->value_14, 0xC004);
}

void shop_draw_comparison_slots(ShopDrawComparisonSlotsOwner *owner)
{
    ShopDrawComparisonSlotsPayload *p = owner->payload_28;
    s32 i;
    s16 id;

    for (i = 0; i < 3; i++) {
        shop_preview_ship_part((s16)p->selector_56, (u16)i);
    }
    for (i = 0; i < 3; i++) {
        id = get_id(i + 0x85);
        if (id != -1) {
            if (id == p->selector_56) {
                text_style_set_colour(0x40201008);
                text_queue_at_position((s32)(lbl_8034B9E8 + p->x_24), (s32)(lbl_8034B9D8 + p->y_28 + (f32)(i * 25)), shop_panel_texts[2]);
            } else {
                text_style_set_colour(0xFF201008);
                draw_values(p, i);
            }
            text_queue_at_position((s32)(lbl_8034B904 + p->x_24), (s32)(lbl_8034B9D8 + p->y_28 + (f32)(i * 25)),
                        item_data_row(get_id(i + 0x85)));
            menu_draw_item_icon(p, &p->x_24, get_id(i + 0x85), -1, 16, (s16)(60 + i * 25), p->alpha_34);
        } else {
            text_style_set_colour(0xFF201008);
            text_queue_at_position((s32)(lbl_8034B904 + p->x_24), (s32)(lbl_8034B9D8 + p->y_28 + (f32)(i * 25)), shop_panel_texts[0]);
            draw_values(p, i);
        }
    }
}
