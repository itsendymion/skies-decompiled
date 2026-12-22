typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct ShopDrawShipItemStatsStats {
    s16 id;
    s16 category;
    s16 unknown;
    s16 values[8];
    s16 tail;
} ShopDrawShipItemStatsStats;

typedef struct ShopDrawShipItemStatsPayload28 {
    f32 field_00;
    u8 pad_04[0x20];
    f32 x_24;
    f32 y_28;
    u8 pad_2c[8];
    f32 alpha_34;
    u8 pad_38[0x1e];
    u16 member_56;
} ShopDrawShipItemStatsPayload28;

typedef struct ShopDrawShipItemStatsTask {
    u8 pad_00[0x28];
    ShopDrawShipItemStatsPayload28 *payload28;
} ShopDrawShipItemStatsTask;

extern u8 game_progress[];
extern void *shop_panel_texts[];
extern const s16 ship_item_stat_offsets[2][4];
extern const f32 lbl_8034B8B4;
extern const f32 lbl_8034B928;
extern const f32 lbl_8034B908;
extern const f32 lbl_8034B92C;
extern const f32 lbl_8034B90C;

extern void text_style_set_colour(s32 color);
extern void text_style_set_depth(f32 value);
extern s32 shop_fill_ship_part_stats(ShopDrawShipItemStatsStats *stats, s32 id);
extern void menu_draw_item_icon(void *context, f32 *xy, s32 id, s32 mode, s32 dx, s32 dy, f32 alpha);
extern void *item_data_row_or_blank(s16 id);
extern void text_queue_at_position(s32 x, s32 y, void *text);
extern void text_queue_number(s16 x, s32 y, s32 value, s32 format);

void shop_draw_ship_item_stats(ShopDrawShipItemStatsTask *self) {
    ShopDrawShipItemStatsStats stats;
    ShopDrawShipItemStatsPayload28 *payload;
    s16 id = ((s16 *)(game_progress + 0x158A))[self->payload28->member_56];
    s16 x;
    s32 y;

    text_style_set_colour(0xff201008);
    text_style_set_depth(lbl_8034B8B4 + self->payload28->field_00);
    shop_fill_ship_part_stats(&stats, id);
    menu_draw_item_icon(self->payload28, &self->payload28->x_24, id, -1, 0x14, 6, self->payload28->alpha_34);
    if (id != -1) {
        payload = self->payload28;
        text_queue_at_position((s32)(lbl_8034B928 + payload->x_24), (s32)(lbl_8034B908 + payload->y_28), item_data_row_or_blank(id));
        y = (s32)(lbl_8034B90C + self->payload28->y_28);
        x = (s32)(self->payload28->x_24 - lbl_8034B92C);
        text_queue_number(x + ship_item_stat_offsets[1][0], y, stats.values[1], 0xc004);
        text_queue_number(x + ship_item_stat_offsets[1][1], y, stats.values[2], 0xc004);
        text_queue_number(x + ship_item_stat_offsets[1][2], y, stats.values[4], 0xc004);
        text_queue_number(x + ship_item_stat_offsets[1][3], y, stats.values[7], 0xc004);
    } else {
        text_queue_at_position((s32)(lbl_8034B928 + self->payload28->x_24), (s32)(lbl_8034B908 + self->payload28->y_28),
                    shop_panel_texts[0]);
        y = (s32)(lbl_8034B90C + self->payload28->y_28);
        x = (s32)(self->payload28->x_24 - lbl_8034B92C);
        text_queue_number(x + ship_item_stat_offsets[1][0], y, stats.values[1], 0xc004);
        text_queue_number(x + ship_item_stat_offsets[1][1], y, stats.values[2], 0xc004);
        text_queue_number(x + ship_item_stat_offsets[1][2], y, stats.values[4], 0xc004);
        text_queue_number(x + ship_item_stat_offsets[1][3], y, stats.values[7], 0xc004);
    }
}
