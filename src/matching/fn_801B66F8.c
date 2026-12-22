typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct ShopDetailWindowTaskPayload24 {
    u8 mode;
} ShopDetailWindowTaskPayload24;

typedef struct ShopDetailWindowTaskPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    char pad_0c[0x40];
    void *field_4c;
} ShopDetailWindowTaskPayload28;

typedef struct ShopDetailWindowTaskRecord {
    char pad_00[0x18];
    u8 flags18;
    u8 state19;
    char pad_1a[0xa];
    ShopDetailWindowTaskPayload24 *payload24;
    ShopDetailWindowTaskPayload28 *payload28;
} ShopDetailWindowTaskRecord;

extern s32 reset_in_progress;
extern char menu_resource_root[];
extern char shop_label_window_sprites[];
extern const f32 lbl_8034B878;
extern const f32 lbl_8034B890;
extern const f32 lbl_8034B898;

extern void panel_record_step(ShopDetailWindowTaskPayload28 *payload);
extern void menu_sprites_draw_run(
    void *arg0,
    void *arg1,
    void *arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    void *arg6);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 arg0);
extern void text_style_set_colour(s32 arg0);
extern void text_colour_stack_pop(s32 arg0);
extern void text_colour_stack_push(void);
extern void text_queue_at_position(s32 x, s32 y, void *data);
extern void panel_record_empty_stub(ShopDetailWindowTaskRecord *self);

void shop_detail_window_task(ShopDetailWindowTaskRecord *self) {
    f32 saved;
    s32 x;
    s32 y;

    if (reset_in_progress != 0) {
        self->state19 = 0xff;
    }

    switch (self->state19) {
    case 0:
    case 0xfe:
        if (self->payload24->mode == 1) {
            break;
        }

        panel_record_step(self->payload28);
        menu_sprites_draw_run(
            menu_resource_root + 8,
            shop_label_window_sprites,
            (void *)4,
            self->payload28->field_00,
            lbl_8034B878,
            lbl_8034B878,
            &self->payload28->field_04);

        saved = text_style_get_depth();
        text_style_set_depth(lbl_8034B890);
        text_colour_stack_push();
        text_style_set_colour(0xff201008);
        x = (s32)(lbl_8034B898 + self->payload28->field_04);
        y = (s32)(lbl_8034B898 + self->payload28->field_08);
        text_queue_at_position(x, y, self->payload28->field_4c);
        text_colour_stack_pop(1);
        text_style_set_depth(saved);
        break;
    case 0xff:
        panel_record_empty_stub(self);
        self->flags18 |= 0x40;
        break;
    }
}
