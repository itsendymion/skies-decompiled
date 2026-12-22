typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct ShopIconWindowTaskPayload24 {
    u8 mode;
} ShopIconWindowTaskPayload24;

typedef struct ShopIconWindowTaskPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
} ShopIconWindowTaskPayload28;

typedef struct ShopIconWindowTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0a];
    ShopIconWindowTaskPayload24 *payload_24;
    ShopIconWindowTaskPayload28 *payload_28;
} ShopIconWindowTaskTask;

extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8AC;
extern const f32 lbl_8034B8B0;
extern const f32 lbl_8034B8B4;
extern char menu_resource_root[];
extern char shop_icon_window_sprites[];

extern void panel_record_step(ShopIconWindowTaskPayload28 *payload);
extern void menu_sprites_draw_run(
    void *arg0,
    void *arg1,
    void *arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    void *arg6);
extern void menu_draw_sprite_with_texture_table(f32 arg0, f32 arg1, f32 arg2);
extern void panel_record_empty_stub(void);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 amount);
extern void text_colour_stack_push(void);

void shop_icon_window_task(ShopIconWindowTaskTask *self) {
    f32 saved;

    switch (self->state_19) {
    case 0:
    case 0xfe:
        if (self->payload_24->mode == 1) {
            break;
        }

        panel_record_step(self->payload_28);
        menu_sprites_draw_run(
            menu_resource_root + 8,
            shop_icon_window_sprites,
            (void *)4,
            self->payload_28->field_00,
            lbl_8034B878,
            lbl_8034B878,
            &self->payload_28->field_04);

        menu_draw_sprite_with_texture_table(
            lbl_8034B8AC + self->payload_28->field_04,
            lbl_8034B8B0 + self->payload_28->field_08,
            lbl_8034B8B4 + self->payload_28->field_00);

        saved = text_style_get_depth();
        text_colour_stack_push();
        text_style_set_colour(0xff201008);
        text_style_set_depth(lbl_8034B8B4 + self->payload_28->field_00);
        text_colour_stack_pop(1);
        text_style_set_depth(saved);
        break;
    case 0xff:
        panel_record_empty_stub();
        self->flags_18 |= 0x40;
        break;
    }
}
