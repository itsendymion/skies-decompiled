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
extern const float lbl_8034B904, lbl_8034B9D8, lbl_8034B9E8;
extern void shop_draw_ship_part_deltas(int, int, u16, u16);
extern void text_style_set_colour(u32);
extern void menu_draw_item_icon(Payload *, float *, s16, int, int, s16, float);
extern void *item_data_row(s16);
extern void text_queue_at_position(int, int, void *);
/* IDs occupy the first short of each ten-byte row in the current task. */
static inline s16 get_id(int index)
{
    return ((s16 *)shop_screen_task->data)[index];
}

void shop_draw_ship_accessory_rows(Task *task)
{
    Payload *p = task->payload;
    int i;
    s16 id;

    for (i = 0; i < 3; i++) {
        id = get_id(i + 0x85);
        if (id != -1) {
            if (id == p->selector) {
                text_style_set_colour(0x40201008);
                text_queue_at_position((int)(lbl_8034B9E8 + p->x),
                            (int)(lbl_8034B9D8 + p->y + (float)(i * 25)),
                            shop_panel_texts[2]);
            } else {
                text_style_set_colour(0xFF201008);
                shop_draw_ship_part_deltas((int)p->x,
                    (int)(lbl_8034B9D8 + p->y + (float)(i * 24)),
                    p->selector, (u16)get_id(i + 0x85));
            }
            text_queue_at_position((int)(lbl_8034B904 + p->x),
                        (int)(lbl_8034B9D8 + p->y + (float)(i * 25)),
                        item_data_row(get_id(i + 0x85)));
            menu_draw_item_icon(p, &p->x, get_id(i + 0x85), -1, 16,
                        (s16)(60 + i * 25), p->alpha);
        } else {
            text_style_set_colour(0xFF201008);
            text_queue_at_position((int)(lbl_8034B904 + p->x),
                        (int)(lbl_8034B9D8 + p->y + (float)(i * 25)),
                        shop_panel_texts[0]);
            shop_draw_ship_part_deltas((int)p->x,
                (int)(lbl_8034B9D8 + p->y + (float)(i * 24)),
                p->selector, (u16)get_id(i + 0x85));
        }
    }
}
