typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct ShopDrawTitledModeBoxTask ShopDrawTitledModeBoxTask;

typedef struct ShopDrawTitledModeBoxPayload24 {
    u8 mode;
    char pad_01[0x47];
    void (*callback)(ShopDrawTitledModeBoxTask *);
} ShopDrawTitledModeBoxPayload24;

typedef struct ShopDrawTitledModeBoxPayload28 {
    f32 field_00;
    char pad_04[0x20];
    f32 field_24;
    f32 field_28;
    f32 field_2c;
    f32 field_30;
    f32 field_34;
    char pad_38[0x1c];
    u16 field_54;
} ShopDrawTitledModeBoxPayload28;

struct ShopDrawTitledModeBoxTask {
    char pad_00[0x18];
    u8 flags18;
    u8 state19;
    char pad_1a[0xa];
    ShopDrawTitledModeBoxPayload24 *payload24;
    ShopDrawTitledModeBoxPayload28 *payload28;
};

typedef struct ShopDrawTitledModeBoxTableEntry {
    void *field_00;
    void *field_04;
} ShopDrawTitledModeBoxTableEntry;

extern char menu_resource_root[];
extern char shop_mode_box_title_sprite[];
extern ShopDrawTitledModeBoxTableEntry shop_mode_box_sprite_lists[];
extern const f32 lbl_8034B878;

extern void panel_record_step(ShopDrawTitledModeBoxPayload28 *payload);
extern void panel_record_update_corners(ShopDrawTitledModeBoxPayload28 *payload);
extern void menu_sprites_draw_run(
    void *arg0,
    void *arg1,
    void *arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    void *arg6);
extern void panel_record_empty_stub(void);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_colour_stack_pop(s32 amount);
extern void text_colour_stack_push(void);

void shop_draw_titled_mode_box(ShopDrawTitledModeBoxTask *self) {
    void (*callback)(ShopDrawTitledModeBoxTask *);
    f32 saved;

    switch (self->state19) {
    case 0:
    case 0xfe:
        if (self->payload24->mode == 1) {
            break;
        }

        panel_record_step(self->payload28);
        panel_record_update_corners(self->payload28);

        menu_sprites_draw_run(
            menu_resource_root + 8,
            shop_mode_box_sprite_lists[self->payload28->field_54].field_00,
            shop_mode_box_sprite_lists[self->payload28->field_54].field_04,
            self->payload28->field_00,
            self->payload28->field_34,
            lbl_8034B878,
            &self->payload28->field_24);

        menu_sprites_draw_run(
            menu_resource_root + 8,
            shop_mode_box_title_sprite,
            (void *)1,
            self->payload28->field_00,
            lbl_8034B878,
            lbl_8034B878,
            &self->payload28->field_2c);

        callback = self->payload24->callback;
        if (callback != 0) {
            saved = text_style_get_depth();
            text_colour_stack_push();
            callback(self);
            text_colour_stack_pop(1);
            text_style_set_depth(saved);
        }
        break;
    case 0xff:
        panel_record_empty_stub();
        self->flags18 |= 0x40;
        break;
    }
}
