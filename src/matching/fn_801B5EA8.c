typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct ShopEquipmentDetailWindowTaskPayload24 {
    u8 mode;
} ShopEquipmentDetailWindowTaskPayload24;

typedef struct ShopEquipmentDetailWindowTaskPayload28 {
    f32 field_00;
    f32 field_04;
} ShopEquipmentDetailWindowTaskPayload28;

typedef struct ShopEquipmentDetailWindowTaskTask {
    char pad_00[0x18];
    u8 flags18;
    u8 state19;
    char pad_1a[0xa];
    ShopEquipmentDetailWindowTaskPayload24 *payload24;
    ShopEquipmentDetailWindowTaskPayload28 *payload28;
} ShopEquipmentDetailWindowTaskTask;

extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8B4;
extern char menu_resource_root[];
extern char shop_text_window_sprites[];

extern void panel_record_step(ShopEquipmentDetailWindowTaskPayload28 *payload);
extern void menu_sprites_draw_run(
    void *arg0,
    void *arg1,
    void *arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    void *arg6);
extern f32 text_style_get_depth(void);
extern void text_colour_stack_push(void);
extern void text_style_set_colour(s32 arg0);
extern void shop_draw_equipment_detail_text(ShopEquipmentDetailWindowTaskTask *task);
extern void text_style_set_depth(f32 arg0);
extern void text_colour_stack_pop(s32 arg0);
extern void panel_record_empty_stub(ShopEquipmentDetailWindowTaskTask *task);

void shop_equipment_detail_window_task(ShopEquipmentDetailWindowTaskTask *self) {
    f32 saved;

    switch (self->state19) {
    case 0:
    case 0xfe:
        if (self->payload24->mode == 1) {
            break;
        }

        panel_record_step(self->payload28);
        menu_sprites_draw_run(
            menu_resource_root + 8,
            shop_text_window_sprites,
            (void *)2,
            self->payload28->field_00,
            lbl_8034B878,
            lbl_8034B878,
            &self->payload28->field_04);

        saved = text_style_get_depth();
        text_colour_stack_push();
        text_style_set_colour(0xff201008);
        shop_draw_equipment_detail_text(self);
        text_style_set_depth(lbl_8034B8B4 + self->payload28->field_00);
        text_colour_stack_pop(1);
        text_style_set_depth(saved);
        break;
    case 0xff:
        panel_record_empty_stub(self);
        self->flags18 |= 0x40;
        break;
    }
}
