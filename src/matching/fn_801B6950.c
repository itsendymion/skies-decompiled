typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct ShopGoldWindowTaskPayload24 {
    u8 mode;
} ShopGoldWindowTaskPayload24;

typedef struct ShopGoldWindowTaskPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    char unknown_14[0x8];
    f32 field_1c;
    f32 field_20;
    f32 field_24;
    f32 field_28;
    f32 field_2c;
    f32 field_30;
    f32 field_34;
    char unknown_38[0x8];
    u8 field_40;
    char unknown_41[0xb];
    void *field_4c;
    char unknown_50[4];
    u16 field_54;
    u16 field_56;
} ShopGoldWindowTaskPayload28;

typedef struct ShopGoldWindowTaskRecord {
    char unknown_00[0x18];
    u8 flags18;
    u8 state19;
    char unknown_1a[0xa];
    ShopGoldWindowTaskPayload24 *payload24;
    ShopGoldWindowTaskPayload28 *payload28;
    s32 field_2c;
} ShopGoldWindowTaskRecord;

typedef struct ShopGoldWindowTaskVector {
    f32 x;
    f32 y;
    f32 z;
} ShopGoldWindowTaskVector;

extern s32 reset_in_progress;
extern char menu_resource_root[];
extern char shop_gold_window_sprites[];
extern void *shop_panel_texts[];
extern u8 game_progress[];
extern const f32 lbl_8034B878;
extern const f32 lbl_8034B898;
extern const f32 lbl_8034B910;
extern const f32 lbl_8034B920;
extern const f32 lbl_8034BA14;
extern const f32 lbl_8034BA18;
extern const f32 lbl_8034BA1C;

extern void panel_record_step(ShopGoldWindowTaskPayload28 *payload);
extern void menu_sprites_draw_run(void *arg0, void *arg1, void *arg2,
                        f32 arg3, f32 arg4, f32 arg5, void *arg6);
extern void panel_record_empty_stub(ShopGoldWindowTaskRecord *self);
extern f32 text_style_get_depth(void);
extern void text_style_set_depth(f32 value);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 value);
extern void text_colour_stack_push(void);
extern void text_queue_at_position(s32 x, s32 y, void *data);
extern void menu_draw_number_sprites(ShopGoldWindowTaskVector *vector, s32 first, s32 second,
                        void *object, f32 value);

void shop_gold_window_task(ShopGoldWindowTaskRecord *self) {
    ShopGoldWindowTaskVector vector;
    f32 saved;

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
            shop_gold_window_sprites,
            (void *)4,
            self->payload28->field_00,
            lbl_8034B878,
            lbl_8034B878,
            &self->payload28->field_04);

        saved = text_style_get_depth();
        text_style_set_depth(lbl_8034BA14);
        text_colour_stack_push();
        text_style_set_colour(0xff201008);
        text_queue_at_position(
            (s32)(lbl_8034B898 + self->payload28->field_04),
            (s32)(lbl_8034B920 + self->payload28->field_08),
            shop_panel_texts[9]);
        text_colour_stack_pop(1);
        text_style_set_depth(saved);

        vector.x = lbl_8034BA18 + self->payload28->field_04;
        vector.y = lbl_8034B910 + self->payload28->field_08;
        vector.z = lbl_8034BA1C;
        menu_draw_number_sprites(&vector, 0, 8, *(void **)(game_progress + 0x34c),
                    self->payload28->field_34);
        break;
    case 0xff:
        panel_record_empty_stub(self);
        self->flags18 |= 0x40;
        break;
    }
}
