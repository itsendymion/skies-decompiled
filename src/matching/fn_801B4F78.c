typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShopDrawShipPartDeltasStats {
    s16 id_00;
    s16 category_02;
    s16 unknown_04;
    s16 values_06[8];
    s16 tail_16;
} ShopDrawShipPartDeltasStats;

__declspec(section ".sdata2") extern const char stat_decrease_mark[];
__declspec(section ".sdata2") extern const char stat_increase_mark[];

extern s32 shop_fill_ship_part_stats(ShopDrawShipPartDeltasStats *stats, s32 id);
extern void text_colour_stack_push(void);
extern s32 item_category(s32 id);
extern void text_style_set_colour(u32 color);
extern void text_queue_at_position(s16 x, s32 y, const char *text);
extern void text_queue_number(s16 x, s32 y, s32 value, s32 format);
extern void text_colour_stack_pop(s32 amount);

static inline void draw_delta(s16 x, s32 offset, s32 y, s16 delta, s32 format)
{
    if (delta != 0) {
        if (delta < 0) {
            text_style_set_colour(0xFFA00000);
            text_queue_at_position(x + offset, y, stat_decrease_mark);
            text_queue_number(x + offset, y, (u16)-delta, format);
        } else {
            text_style_set_colour(0xFF00A000);
            text_queue_at_position(x + offset, y, stat_increase_mark);
            text_queue_number(x + offset, y, delta, format);
        }
    }
}

void shop_draw_ship_part_deltas(s32 x, s32 y, s16 current, s16 candidate)
{
    ShopDrawShipPartDeltasStats after;
    ShopDrawShipPartDeltasStats before;
    s16 delta_0;
    s16 delta_1;
    s16 delta_2;
    s16 delta_3;
    s16 delta_4;
    s16 delta_5;
    s16 delta_6;
    s16 delta_7;
    s32 kind;
    s32 id;

    id = current;
    shop_fill_ship_part_stats(&before, id);
    shop_fill_ship_part_stats(&after, candidate);
    delta_0 = before.values_06[0] - after.values_06[0];
    delta_1 = before.values_06[1] - after.values_06[1];
    delta_2 = before.values_06[2] - after.values_06[2];
    delta_3 = before.values_06[3] - after.values_06[3];
    delta_4 = before.values_06[4] - after.values_06[4];
    delta_5 = after.values_06[5] - before.values_06[5];
    delta_6 = before.values_06[6] - after.values_06[6];
    delta_7 = before.values_06[7] - after.values_06[7];
    text_colour_stack_push();
    kind = item_category(id);
    switch (kind) {
    case 5:
        draw_delta(x, 0xF0, y, delta_0, 0xC004);
        draw_delta(x, 0x126, y, delta_3, 0xC004);
        draw_delta(x, 0x15C, y, delta_5, 0xC004);
        draw_delta(x, 0x1A4, y, delta_6, 0xC002);
        break;
    case 6:
        draw_delta(x, 0xF0, y, delta_1, 0xC004);
        draw_delta(x, 0x126, y, delta_2, 0xC004);
        draw_delta(x, 0x15C, y, delta_4, 0xC004);
        draw_delta(x, 0x192, y, delta_7, 0xC004);
        break;
    }
    text_colour_stack_pop(1);
}
