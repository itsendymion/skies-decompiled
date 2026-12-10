typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct WindowItem {
    u32 color_00;
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x0E];
    s16 id_1A;
    u8 pad_1C[0x02];
    s16 type_1E;
    u8 pad_20[0x02];
    u8 alpha_22;
    u8 pad_23;
} WindowItem;

typedef struct WindowBox {
    char text_00[0x10];
    f32 x_10;
    f32 y_14;
    f32 text_x_18;
    f32 text_y_1C;
    void *font_20;
    WindowItem items_24[8];
    u8 pad_144[0x2C];
    f32 depth_170;
    s16 index_174;
    s16 style_176;
    u8 alpha_178;
    u8 pad_179[0x03];
} WindowBox;

typedef struct Window {
    u32 flags_00;
    u8 pad_04[0x0C];
    s16 icon_10;
    s16 kind_12;
    u8 pad_14[0x2E];
    s16 timer_42;
    u8 pad_44[0x06];
    s16 mode_4A;
    u8 pad_4C[0x2C];
    WindowBox box_78;
    void *tasks_1F4;
    u8 pad_1F8[0x02];
    s16 blink_1FA;
} Window;

typedef struct WindowIcon {
    Window *window_00;
    void *resource_04;
    s32 image_08;
    u8 pad_0C[0x3C];
    f32 depth_48;
    u8 pad_4C[0x02];
    s16 frame_4E;
    u8 pad_50[0x04];
    s16 slot_54;
    u8 pad_56[0x0A];
} WindowIcon;

typedef struct WindowTask {
    u8 pad_00[0x24];
    WindowIcon *icon_24;
} WindowTask;

extern void *task_layer4;

extern unsigned long strlen(const char *s);
extern void *memset(void *dst, int value, unsigned long size);
extern int fn_8025EF88(const char *left, const char *right);
extern int fn_8025F1F4(const char *text);
extern int fn_8025CB24(char *buffer, const char *format, ...);
extern double fn_802623AC(double value);
extern void *arena_allocate_tracked(u32 size);
extern void *window_effect_task_by_index(s16 index);
extern WindowTask *task_create_after_parent(void *parent, void *callback);
extern WindowTask *task_set_task(void *parent, void *callback);
extern s32 status_window_find_texture_by_prefix(void *resource, const char *name);
extern void status_window_draw_gauge(WindowBox *box, void *resource);
extern void status_window_choose_blink_colours(u32 *colors, s16 index, s16 value, u32 alpha);
/* Retail sets unused r8 = 0 at C75C/C780/C9FC/CA2C; both frame callees kill it before use. */
extern void status_window_draw_gradient_rect(s16 x0, int y0, s16 x1, s16 y1, u32 *colors, int mode, f32 depth);
extern void status_window_draw_flat_rect(s16 x0, int y0, s16 x1, s16 y1, u32 color, int mode, f32 depth);
extern void status_window_draw_number_strip(f32 depth, s16 x, int y, void *font, s16 index, int alternate, s8 alpha);
extern void status_window_spawn_digit_tasks(f32 depth, Window *window, void *resource, s32 value, s16 count, s16 kind);
extern void status_window_draw_number(void *resource, s16 x, int y, s32 value, s16 count, s16 kind, u8 alpha, f32 depth);
extern void status_window_draw_ui_quad(f32 depth, s16 x, int y, s16 alternate, void *resource, int index, u8 alpha);
extern void status_window_draw_item_icon(int x0, int y0, s16 x1, s16 y1, void *resource, f32 depth, u32 *color, int alternate);

static inline void fn_8021C62C_init_icon(WindowTask *task, Window *window, void *resource, f32 depth, s16 id,
                                         s16 frame, s16 slot)
{
    WindowIcon *icon;
    char name[16];

    task->icon_24 = arena_allocate_tracked(0x60);
    memset(task->icon_24, 0, 0x60);
    icon = task->icon_24;
    icon->window_00 = window;
    icon->resource_04 = resource;
    fn_8025CB24(name, "icon3%02d", id);
    icon->image_08 = status_window_find_texture_by_prefix(resource, name);
    icon->frame_4E = frame;
    icon->slot_54 = slot;
    icon->depth_48 = depth;
}

static inline u32 fn_8021C62C_item_color(WindowBox *box, WindowItem *item)
{
    u8 alpha = (f32)fn_802623AC(item->alpha_22 * (box->alpha_178 / 255.0f));

    return (alpha << 24) | 0xFFFFFF;
}

static inline u8 fn_8021C62C_part2(Window *window, WindowBox *box, void *resource)
{
    u8 alpha;

    if (window->kind_12 != 9) {
        status_window_draw_gauge(box, resource);
    }
    alpha = (f32)fn_802623AC(150.0f * (box->alpha_178 / 255.0f));
    return alpha;
}

void status_window_draw_layout(Window *window, void *resource, s16 layout)
{
    s8 count;
    s16 text_length;
    s8 length;
    WindowBox *box;
    char *text;
    u32 colors[4];
    s32 grid_y;
    s16 left;
    s16 y1;
    s16 grid_right;
    s32 y;
    s32 pos;
    s32 cell;
    s16 right;
    u8 alpha;
    s16 bottom;
    s32 slot;
    s32 blink;
    s16 text_x = 0;
    s16 item_x = 0;
    s16 x;
    s32 i;
    s32 j;

    if (resource == 0) {
        return;
    }
    box = &window->box_78;
    text = box->text_00;
    alpha = fn_8021C62C_part2(window, box, resource);
    x = box->x_10;
    y = box->y_14;

    switch (layout) {
    case 1:
    case 2:
        left = x + 0x60;
        y1 = y;
        if (window->mode_4A == 0) {
            window->blink_1FA++;
            if (window->blink_1FA > 39) {
                window->blink_1FA = 0;
            }
            status_window_choose_blink_colours(colors, window->icon_10, window->blink_1FA, alpha);
            status_window_draw_gradient_rect(x, y - 16, left, y1, colors, 0, -1.12f);
        } else {
            status_window_draw_flat_rect(x, y - 16, left, y1, alpha << 24, 0, -1.12f);
        }
        status_window_draw_number_strip(-1.11f, x, y - 16, box->font_20, box->index_174, 0, box->alpha_178);
        break;
    case 3:
    case 6:
    case 8:
    case 10:
        if (fn_8025EF88(text, "") != 0) {
            x += 0x30 - strlen(text) * 6;
            strlen(text);
            box->text_x_18 = x;
            box->text_y_1C = (s16)(y - 16);
            if (window->flags_00 & 0x800000) {
                text_length = strlen(text);
                status_window_spawn_digit_tasks(box->depth_170, window, resource, fn_8025F1F4(text), text_length, box->style_176);
                window->flags_00 &= 0xFF7FFFFF;
                window->timer_42 = 60;
            } else if (!(window->flags_00 & 0x400000)) {
                text_length = strlen(text);
                status_window_draw_number(resource, x, y - 16, fn_8025F1F4(text), text_length, box->style_176, box->alpha_178,
                            -2.02 - 0.01 * window->icon_10);
            }
            window->timer_42--;
            if (window->timer_42 <= 0) {
                window->flags_00 &= 0xFF7FFFFF;
                window->flags_00 &= 0xFFBFFFFF;
            }
            if (layout == 10) {
                status_window_draw_ui_quad(box->depth_170, x - 25, y - 16, 0, resource, 0, box->alpha_178);
                status_window_draw_ui_quad(box->depth_170, x + strlen(text) * 13 + 1, y - 16, 1, resource, 0,
                            box->alpha_178);
            }
        } else {
            left = x + 0x60;
            y1 = y;
            if (window->flags_00 & 0x800000) {
                window->flags_00 &= 0xFF7FFFFF;
            }
            if (window->mode_4A == 0) {
                window->blink_1FA++;
            if (window->blink_1FA > 39) {
                    window->blink_1FA = 0;
                }
                status_window_choose_blink_colours(colors, window->icon_10, window->blink_1FA, alpha);
                status_window_draw_gradient_rect(x, y - 16, left, y1, colors, 0, box->depth_170 - 0.21);
            } else {
                status_window_draw_flat_rect(x, y - 16, left, y1, alpha << 24, 0, box->depth_170 - 0.21);
            }
            status_window_draw_number_strip(box->depth_170, x, y - 16, box->font_20, box->index_174, 0, box->alpha_178);
        }
        break;
    case 4:
        i = 0;
        count = 0;
        while (box->items_24[i].id_1A >= 0) {
            count++;
            if (++i >= 3) {
                break;
            }
        }
        length = strlen(text);
        switch (count) {
        case 0:
            text_x = x + 0x30 - length * 6;
            break;
        case 1:
            item_x = x + 0x3C;
            text_x = x + 0x18 - length * 6;
            break;
        case 2:
            item_x = x + 0x30;
            text_x = x + 0x18 - length * 6;
            break;
        case 3:
            if (length <= 2) {
                item_x = x + 0x18;
            } else {
                item_x = x + 0x24;
            }
            text_x = x + 0x0C - length * 6;
            break;
        }
        bottom = y;
        blink = 0;
        if (window->flags_00 & 0x20000000) {
            for (i = 0; i < 3; i++) {
                if (box->items_24[i].id_1A >= 0) {
                    blink = 1;
                    window->timer_42 = 60;
                    break;
                }
            }
            window->flags_00 &= 0xDFFFFFFF;
        } else if (window->timer_42--, window->timer_42 <= 0) {
            window->flags_00 &= 0xDFFFFFFF;
            window->flags_00 &= 0xEFFFFFFF;
        }
        for (slot = 0; slot < count; slot++) {
            if (box->items_24[slot].id_1A >= 0) {
                s32 edge = item_x + slot * 0x18;

                left = edge;
                right = (s16)edge + 0x18;

                box->items_24[slot].x_04 = left;
                box->items_24[slot].y_08 = (s16)(y - 24);
                box->items_24[slot].color_00 = fn_8021C62C_item_color(box, &box->items_24[slot]);
                if (blink == 1) {
                    fn_8021C62C_init_icon(task_create_after_parent(window->tasks_1F4, window_effect_task_by_index(0)), window, resource, box->depth_170, box->items_24[slot].id_1A, 0, slot);
                } else if (!(window->flags_00 & 0x10000000)) {
                    status_window_draw_item_icon(left, y - 24, right, bottom, resource, box->depth_170, &box->items_24[slot].color_00, 0);
                }
            }
        }
        pos = box->y_14 - 16.0f;
        if (fn_8025EF88(text, "") != 0) {
            box->text_x_18 = text_x;
            box->text_y_1C = (s16)pos;
            if (window->flags_00 & 0x800000) {
                text_length = strlen(text);
                status_window_spawn_digit_tasks(box->depth_170, window, resource, fn_8025F1F4(text), text_length, box->style_176);
                window->flags_00 &= 0xFF7FFFFF;
                window->timer_42 = 60;
            } else if (!(window->flags_00 & 0x400000)) {
                text_length = strlen(text);
                status_window_draw_number(resource, text_x, pos, fn_8025F1F4(text), text_length, box->style_176, box->alpha_178,
                            -2.02 - 0.01 * window->icon_10);
            }
            window->timer_42--;
            if (window->timer_42 <= 0) {
                window->flags_00 &= 0xFF7FFFFF;
                window->flags_00 &= 0xFFBFFFFF;
            }
        } else {
            window->flags_00 &= 0xFF7FFFFF;
        }
        break;
    case 5:
    case 9:
        /* This row reuses the scratch locals of the other layouts: `bottom` is the
         * row's running left edge, `right` its bottom edge, `y1` a cell's right edge,
         * `i` the "new icons" flag once the count is consumed, and `pos` the slot. */
        i = 1;
        while (box->items_24[i].id_1A >= 0) {
            if (++i >= 3) {
                break;
            }
        }
        bottom = x + (0x30 - i * 12);
        right = y;
        i = 0;
        if (layout == 5) {
            if (window->flags_00 & 0x20000000) {
                for (j = 0; j < 3; j++) {
                    if (box->items_24[j].id_1A >= 0) {
                        i = 1;
                        window->timer_42 = 60;
                        break;
                    }
                }
                window->flags_00 &= 0xDFFFFFFF;
            } else if (window->timer_42--, window->timer_42 <= 0) {
                window->flags_00 &= 0xDFFFFFFF;
                window->flags_00 &= 0xEFFFFFFF;
            }
        }
        for (pos = 0; pos < 3; pos++) {
            if (box->items_24[pos].id_1A >= 0) {
                s32 edge = bottom + pos * 0x18;

                left = edge;
                y1 = (s16)edge + 0x18;

                box->items_24[pos].x_04 = left;
                box->items_24[pos].y_08 = (s16)(y - 24);
                box->items_24[pos].color_00 = fn_8021C62C_item_color(box, &box->items_24[pos]);
                if (layout == 9) {
                    if (window->flags_00 & 0x2000000) {
                        fn_8021C62C_init_icon(task_create_after_parent(window->tasks_1F4, window_effect_task_by_index(2)), window, resource, box->depth_170, box->items_24[pos].id_1A, 0, pos);
                        window->flags_00 &= 0xFDFFFFFF;
                        window->timer_42 = 60;
                    } else if (!(window->flags_00 & 0x1000000)) {
                        status_window_draw_item_icon(left, y - 24, y1, right, resource, box->depth_170, &box->items_24[pos].color_00, 0);
                    }
                    window->timer_42--;
                    if (window->timer_42 <= 0) {
                        window->flags_00 &= 0xFDFFFFFF;
                        window->flags_00 &= 0xFEFFFFFF;
                    }
                } else if (i == 1) {
                    fn_8021C62C_init_icon(task_create_after_parent(window->tasks_1F4, window_effect_task_by_index(0)), window, resource, box->depth_170, box->items_24[pos].id_1A, 0, pos);
                    window->flags_00 &= 0xDFFFFFFF;
                    window->timer_42 = 60;
                } else if (!(window->flags_00 & 0x10000000)) {
                    status_window_draw_item_icon(left, y - 24, y1, right, resource, box->depth_170, &box->items_24[pos].color_00, 0);
                }
            }
        }
        break;
    }

    switch (layout) {
    case 1:
    case 2:
    case 6:
    case 8:
        blink = 0;
        if (window->flags_00 & 0x8000000) {
            for (i = 0; i < 8; i++) {
                if (box->items_24[i].id_1A >= 0 && box->items_24[i].type_1E == 2) {
                    blink = 1;
                    window->timer_42 = 120;
                    break;
                }
            }
            window->flags_00 &= 0xF7FFFFFF;
        } else if (window->timer_42--, window->timer_42 <= 0) {
            window->flags_00 &= 0xF7FFFFFF;
            window->flags_00 &= 0xFBFFFFFF;
        }
        for (cell = 0; cell < 8; cell++) {
            if (box->items_24[cell].id_1A >= 0) {
                pos = box->x_10 + (f32)((cell % 4) * 0x18);
                grid_y = 8.0f + box->y_14 + (f32)((cell / 4) * 0x18);
                grid_right = pos + 0x18;
                y1 = grid_y + 0x18;

                box->items_24[cell].x_04 = (s16)pos;
                box->items_24[cell].y_08 = (s16)grid_y;
                box->items_24[cell].color_00 = fn_8021C62C_item_color(box, &box->items_24[cell]);
                if (box->items_24[cell].type_1E != 2) {
                    status_window_draw_item_icon(pos, grid_y, grid_right, y1, resource, box->depth_170 - 2.0f,
                                &box->items_24[cell].color_00, 0);
                } else if (blink == 1) {
                    window->flags_00 |= 0x4000000u;
                    for (i = 0; i < 24; i++) {
                        fn_8021C62C_init_icon(task_set_task(task_layer4, window_effect_task_by_index(1)), window, resource,
                                              box->depth_170, box->items_24[cell].id_1A, i, cell);
                    }
                }
            }
        }
        break;
    }
}
