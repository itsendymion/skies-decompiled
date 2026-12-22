typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct ShopDescriptionWindowTaskPair {
    void *data;
    void *extra;
} ShopDescriptionWindowTaskPair;

typedef struct ShopDescriptionWindowTaskDataEntry {
    f32 field_00;
    f32 field_04;
} ShopDescriptionWindowTaskDataEntry;

typedef struct ShopDescriptionWindowTaskPayload24 {
    u8 mode;
} ShopDescriptionWindowTaskPayload24;

typedef struct ShopDescriptionWindowTaskPayload28 {
    f32 field_00;
    char pad_04[0x20];
    f32 field_24;
    f32 field_28;
    f32 field_2c;
    f32 field_30;
    f32 field_34;
    char pad_38[0x14];
    void *field_4c;
    char pad_50[0x4];
    u16 field_54;
    u16 field_56;
} ShopDescriptionWindowTaskPayload28;

typedef struct ShopDescriptionWindowTaskRecord {
    char pad_00[0x18];
    u8 flags18;
    u8 state19;
    char pad_1a[0xa];
    ShopDescriptionWindowTaskPayload24 *payload24;
    ShopDescriptionWindowTaskPayload28 *payload28;
} ShopDescriptionWindowTaskRecord;

extern ShopDescriptionWindowTaskPair shop_description_sprite_lists[];
extern char shop_description_window_sprite[];
extern ShopDescriptionWindowTaskDataEntry shop_mode_buttons[];
extern char menu_resource_root[];
extern s32 reset_in_progress;
extern f32 lbl_8034B878;
extern f32 lbl_8034B8B0;
extern f32 lbl_8034B8B4;

extern void panel_record_step(ShopDescriptionWindowTaskPayload28 *arg0);
extern void panel_record_update_corners(ShopDescriptionWindowTaskPayload28 *arg0);
extern void menu_sprites_draw_run(
    void *arg0,
    void *arg1,
    void *arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    void *arg6);
extern void panel_record_empty_stub(ShopDescriptionWindowTaskRecord *arg0);
extern void text_queue_at_position(s32 arg0, s32 arg1, void *arg2);
extern void text_style_set_depth(f32 arg0);
extern f32 text_style_get_depth(void);
extern void text_style_set_colour(s32 arg0);
extern void text_colour_stack_pop(s32 arg0);
extern void text_colour_stack_push(void);

/* Description window task callback: animates its panel record, draws the
 * frame items and the text pointer at +0x4C; state 0xFF finishes the task.
 */
void shop_description_window_task(ShopDescriptionWindowTaskRecord *self) {
    ShopDescriptionWindowTaskPayload28 *payload;
    f32 saved;
    s32 x;
    s32 y;

    if (reset_in_progress != 0) {
        self->state19 = 0xff;
    }

    switch (self->state19) {
    case 0:
    case 0xfe:
        /* mode 1: window hidden */
        if (self->payload24->mode == 1) {
            break;
        }

        panel_record_step(self->payload28);
        panel_record_update_corners(self->payload28);

        payload = self->payload28;
        menu_sprites_draw_run(
            menu_resource_root + 8,
            shop_description_sprite_lists[payload->field_54].data,
            shop_description_sprite_lists[payload->field_54].extra,
            payload->field_00,
            payload->field_34,
            lbl_8034B878,
            &payload->field_24);

        payload = self->payload28;
        menu_sprites_draw_run(
            menu_resource_root + 8,
            shop_description_window_sprite,
            (void *)1,
            payload->field_00,
            lbl_8034B878,
            lbl_8034B878,
            &payload->field_2c);

        saved = text_style_get_depth();
        text_colour_stack_push();
        text_style_set_colour(0xff201008);
        text_style_set_depth(lbl_8034B8B4 + self->payload28->field_00);

        payload = self->payload28;
        x = (s32)(payload->field_24 + shop_mode_buttons[payload->field_56].field_04);
        y = (s32)(lbl_8034B8B0 + payload->field_28);
        text_queue_at_position(x, y, payload->field_4c);
        text_colour_stack_pop(1);
        text_style_set_depth(saved);
        break;
    case 0xff:
        panel_record_empty_stub(self);
        self->flags18 |= 0x40;
        break;
    }
}
