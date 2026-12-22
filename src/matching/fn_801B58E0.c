typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShopPagedItemListTaskMode {
    u8 mode_00;
} ShopPagedItemListTaskMode;

typedef struct ShopPagedItemListTaskWindow {
    f32 depth_00;
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x10];
    f32 width_1C;
    f32 height_20;
} ShopPagedItemListTaskWindow;

typedef struct ShopPagedItemListTaskCursor {
    f32 x_00;
    f32 y_04;
    f32 offset_x_08;
    f32 offset_y_0C;
    f32 scale_10;
    u16 phase_14;
    u8 pad_16[2];
    u16 page_18;
    u8 pad_1A[4];
    u8 frame_1E;
    u8 flags_1F;
} ShopPagedItemListTaskCursor;

typedef struct ShopPagedItemListTaskPoint {
    f32 x;
    f32 y;
} ShopPagedItemListTaskPoint;

typedef struct ShopPagedItemListTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    ShopPagedItemListTaskMode *mode_24;
    ShopPagedItemListTaskWindow *window_28;
    u8 pad_2C[4];
    ShopPagedItemListTaskCursor *cursor_30;
    u8 pad_34[4];
    ShopPagedItemListTaskPoint *anchor_38;
} ShopPagedItemListTaskTask;

typedef struct ShopPagedItemListTaskItem {
    s8 disabled_00;
    u8 pad_01;
    s16 id_02;
    u8 pad_04[2];
} ShopPagedItemListTaskItem;

typedef struct ShopPagedItemListTaskList {
    u8 pad_00[8];
    ShopPagedItemListTaskItem items_08[][6];
} ShopPagedItemListTaskList;

typedef struct ShopPagedItemListTaskRoot {
    u8 pad_00[0x2C];
    ShopPagedItemListTaskList *list_2C;
} ShopPagedItemListTaskRoot;

extern int reset_in_progress;
extern char menu_resource_root[];
extern char discovery_list_window_sprites[];
extern char shop_list_cursor_sprite[];
extern ShopPagedItemListTaskRoot *shop_screen_task;

extern void panel_record_step(ShopPagedItemListTaskWindow *window);
extern s32 menu_sprites_draw_run(void *owners, void *items, s32 count, void *origin, f32 depth, f32 scale_x, f32 scale_y);
extern void menu_sprites_draw_placed_list(void *owners, void *items, s32 unused, f32 depth, f32 scale_x, f32 scale_y, void *origin, u16 index);
extern f32 angle_cosine_16bit(s32 angle);
extern void menu_panel_draw_anchor_marker(ShopPagedItemListTaskTask *task);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 color);
extern void text_colour_stack_pop(s32 amount);
extern void text_colour_stack_push(void);
extern void menu_draw_item_icon(ShopPagedItemListTaskWindow *window, f32 *xy, s32 id, s32 mode, s32 dx, s32 dy, f32 alpha);
extern void *item_data_row(s16 id);
extern s32 item_base_price(s32 id);
extern void *text_queue_at_position(s32 x, s32 y, const char *text);
extern void text_queue_number(s32 x, s32 y, s32 value, u32 packed);
extern void panel_record_empty_stub(ShopPagedItemListTaskTask *task);

static inline void draw_window_cursor(ShopPagedItemListTaskTask *self)
{
    char *frame;
    ShopPagedItemListTaskWindow *window;
    ShopPagedItemListTaskCursor *cursor;
        panel_record_step(self->window_28);
        frame = menu_resource_root + 8;
        menu_sprites_draw_run(frame, discovery_list_window_sprites, 4, &self->window_28->x_04,
                    self->window_28->depth_00, 1.0f, 1.0f);
        cursor = self->cursor_30;
        window = self->window_28;
        if ((cursor->flags_1F & 1) && cursor->frame_1E != 0xFF) {
            f32 scale = 0.0f;

            if (cursor->flags_1F & 2) {
                cursor->x_00 = window->x_04 + cursor->offset_x_08;
                cursor->y_04 = window->y_08 + cursor->offset_y_0C;
                cursor->scale_10 = 0.3f * angle_cosine_16bit(cursor->phase_14) + 1.0f;
                cursor->phase_14 += 0x800;
                scale = cursor->scale_10;
            }
            menu_sprites_draw_placed_list(frame, shop_list_cursor_sprite, 1, window->depth_00, scale, 1.0f,
                        cursor, cursor->frame_1E);
        }
}

void shop_paged_item_list_task(ShopPagedItemListTaskTask *self)
{
    f32 saved;
    u32 i;
    ShopPagedItemListTaskItem *item;
    ShopPagedItemListTaskWindow *text;

    if (reset_in_progress != 0) {
        self->state_19 = 0xFF;
    }
    switch (self->state_19) {
    case 0:
    case 0xFE:
        if (self->mode_24->mode_00 == 1) {
            break;
        }
        draw_window_cursor(self);
        self->anchor_38->x = self->window_28->x_04;
        self->anchor_38->y = self->window_28->y_08;
        menu_panel_draw_anchor_marker(self);
        saved = text_style_get_depth();
        text_colour_stack_push();
        text_style_set_colour(0xFF201008);
        text_style_set_depth(-27.5f + self->window_28->depth_00);
        item = shop_screen_task->list_2C->items_08[self->cursor_30->page_18];
        for (i = 0; i < 6; i++) {
            if (item->id_02 != -1) {
                if (item->disabled_00 == 0) {
                    text_style_set_colour(0xFF201008);
                } else {
                    text_style_set_colour(0x40201008);
                }
                menu_draw_item_icon(self->window_28, &self->window_28->x_04, item->id_02, -1, 16, (s16)(i * 24 + 12),
                            item->disabled_00 == 0 ? 1.0f : 0.6f);
                if (item->id_02 != -1) {
                    text = self->window_28;
                    text_queue_at_position((s32)(42.0f + (text->x_04 + text->width_1C)),
                                (s32)(12.0f + (text->y_08 - text->height_20) + (f32)(i * 24)),
                                item_data_row(item->id_02));
                }
                text = self->window_28;
                text_queue_number((s32)(236.0f + (text->x_04 + text->width_1C)),
                            (s32)(12.0f + (text->y_08 - text->height_20) + (f32)(i * 24)),
                            (u16)item_base_price(item->id_02), 0xC008);
            }
            item++;
        }
        text_colour_stack_pop(1);
        text_style_set_depth(saved);
        break;
    case 0xFF:
        panel_record_empty_stub(self);
        self->flags_18 |= 0x40;
        break;
    }
}
