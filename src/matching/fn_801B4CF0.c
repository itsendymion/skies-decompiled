typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef struct Payload {
    u8 pad0[0x24];
    float x, y;
    u8 pad2C[8];
    float alpha;
    u8 pad38[0x1E];
    u16 selector;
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
extern void shop_draw_ship_part_deltas(int,int,u16,u16);
extern void text_style_set_colour(u32);
extern void menu_draw_item_icon(Payload *,float *,s16,int,int,s16,float);
extern void *item_data_row(s16);
extern void text_queue_at_position(int,int,void *);
/* IDs occupy the first short of each ten-byte row in the current task. */
static inline s16 get_id(int index)
{
    return ((s16 *)shop_screen_task->data)[index];
}

void shop_draw_ship_cannon_rows(Task *task)
{
    Payload *p = task->payload;
    int i;
    int label;
    u32 color;
    float alpha;

    for (i = 0; i < 4; i++) {
        switch (ship_slot_part_status((s16)i, (s16)p->selector)) {
        case 0:
            color = 0xFF201008;
            label = -1;
            alpha = p->alpha;
            shop_draw_ship_part_deltas((int)p->x,
                (int)(lbl_8034B9D8 + p->y + (float)(i * 24)),
                p->selector, (u16)get_id(i * 5 + 0x6C));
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
