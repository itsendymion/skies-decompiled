typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct SaveDisplayDrawThreeItemBoxPayload24 {
    u8 mode;
} SaveDisplayDrawThreeItemBoxPayload24;

typedef struct SaveDisplayDrawThreeItemBoxPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u8 pad_14[0x20];
    f32 field_34;
    u8 pad_38[0x08];
    u8 field_40;
    u8 pad_41[0x0B];
    void *field_4c;
    u8 pad_50[0x04];
    unsigned short field_54;
} SaveDisplayDrawThreeItemBoxPayload28;

typedef struct SaveDisplayDrawThreeItemBoxParentPayload {
    u8 pad_00[0x18];
    f32 field_18;
} SaveDisplayDrawThreeItemBoxParentPayload;

typedef struct SaveDisplayDrawThreeItemBoxParent {
    u8 pad_00[0x24];
    SaveDisplayDrawThreeItemBoxParentPayload *payload_24;
} SaveDisplayDrawThreeItemBoxParent;

typedef struct SaveDisplayDrawThreeItemBoxObject {
    u8 pad_00[0x08];
    SaveDisplayDrawThreeItemBoxParent *parent_08;
    u8 pad_0c[0x0C];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0A];
    SaveDisplayDrawThreeItemBoxPayload24 *payload_24;
    SaveDisplayDrawThreeItemBoxPayload28 *payload_28;
} SaveDisplayDrawThreeItemBoxObject;

extern const f32 lbl_8034B6B4;
extern const f32 lbl_8034B710;
extern const f32 lbl_8034B714;
extern const f32 lbl_8034B750;
extern char menu_resource_root[];
extern char save_three_item_box_sprites[];

extern void panel_record_step(SaveDisplayDrawThreeItemBoxPayload28 *payload);
extern void menu_sprites_draw_run(
    void *arg0,
    void *arg1,
    void *arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    void *arg6);
extern void text_queue_at_position(s32 x, s32 y, void *text);
extern void text_style_set_depth(f32 value);
extern f32 text_style_get_depth(void);
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 amount);
extern void text_colour_stack_push(void);

void save_display_draw_three_item_box(SaveDisplayDrawThreeItemBoxObject *self) {
    SaveDisplayDrawThreeItemBoxPayload28 *payload;
    f32 x;
    f32 y;
    f32 saved;

    switch (self->state_19) {
    case 0:
    case 0xfe:
        if (self->payload_24->mode == 1) {
            break;
        }

        panel_record_step(self->payload_28);
        payload = self->payload_28;
        menu_sprites_draw_run(
            menu_resource_root + 8,
            save_three_item_box_sprites,
            (void *)3,
            payload->field_00,
            payload->field_34 * self->parent_08->payload_24->field_18,
            lbl_8034B6B4,
            &payload->field_04);

        saved = text_style_get_depth();
        y = lbl_8034B710 + self->payload_28->field_08;
        x = lbl_8034B750 + self->payload_28->field_04;
        if (self->payload_28->field_4c != 0) {
            text_colour_stack_push();
            text_style_set_colour(0xff201008);
            text_style_set_depth(lbl_8034B714 + self->payload_28->field_00);
            text_queue_at_position(
                (s32)x,
                (s32)y,
                self->payload_28->field_4c);
            text_colour_stack_pop(1);
        }
        text_style_set_depth(saved);
        break;
    case 0xff:
        self->flags_18 |= 0x40;
        break;
    }
}
