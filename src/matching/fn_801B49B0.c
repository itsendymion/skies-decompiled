typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef struct Stats {
    u8 pad_00[6];
    s16 values[10];
    u8 pad_1A[0x8E];
} Stats;

typedef struct Payload {
    u8 pad0[0x24];
    float x;
    float y;
    u8 pad2C[8];
    float alpha;
    u8 pad38[0x1E];
    u16 selector;
    u8 pad58[0x290];
    Stats stats[4];
} Payload;
typedef struct Task {
    u8 pad0[0x24];
    u8 *data;
    Payload *payload;
} Task;
extern Task *shop_screen_task;
extern void *shop_panel_texts[];
extern const float lbl_8034B904,lbl_8034B9D8,lbl_8034B8F8,lbl_8034B9A0;
extern s16 ship_slot_part_status(s16,s16);
extern void text_style_set_colour(u32);
extern void menu_draw_item_icon(Payload *,float *,s16,int,int,s16,float);
extern void *item_data_row(s16);
extern void text_queue_at_position(int,int,void *);
/* IDs occupy the first short of each ten-byte row in the current task. */
static inline s16 get_id(int index)
{
    return ((s16 *)shop_screen_task->data)[index];
}

extern const s16 ship_part_stat_offsets[2][4];
extern void shop_preview_ship_part(s16 selector, u16 row);
extern void text_queue_number(s16 x, int y, int value, int format);

static inline void draw_stats(Stats *stats, s16 x, int y)
{
    text_queue_number(x + ship_part_stat_offsets[0][0], y, stats->values[0], 0xC004);
    text_queue_number(x + ship_part_stat_offsets[0][1], y, stats->values[3], 0xC004);
    text_queue_number(x + ship_part_stat_offsets[0][2], y, stats->values[5], 0xC004);
    text_queue_number(x + ship_part_stat_offsets[0][3], y, stats->values[6], 0xC001);
}

void shop_draw_ship_cannon_stat_rows(Task *task)
{
    Payload *p = task->payload;
    int i;
    int label;
    u32 color;
    float alpha;

    for (i = 0; i < 4; i++) {
        shop_preview_ship_part((s16)p->selector, (u16)i);
    }
    for (i = 0; i < 4; i++) {
        switch (ship_slot_part_status((s16)i, (s16)p->selector)) {
        case 0:
            color = 0xFF201008;
            label = -1;
            alpha = p->alpha;
            text_style_set_colour(color);
            draw_stats(&shop_screen_task->payload->stats[i], (s16)p->x,
                       (int)(lbl_8034B9D8 + p->y + (float)(i * 24)));
            break;
        case 1:
            color = 0x40201008;
            label = 2;
            alpha = lbl_8034B8F8 * p->alpha;
            break;
        case 2:
            color = 0x40201008;
            label = 1;
            alpha = lbl_8034B8F8 * p->alpha;
            break;
        }
        text_style_set_colour(color);
        menu_draw_item_icon(p, &p->x, get_id(i * 5 + 0x6C), -1, 16,
                    (s16)(60 + i * 25), alpha);
        text_queue_at_position((int)(lbl_8034B904 + p->x),
                    (int)(lbl_8034B9D8 + p->y + (float)(i * 25)),
                    item_data_row(get_id(i * 5 + 0x6C)));
        if (label != -1) {
            text_queue_at_position((int)(lbl_8034B9A0 + p->x),
                        (int)(lbl_8034B9D8 + p->y + (float)(i * 25)),
                        shop_panel_texts[label]);
        }
    }
}
