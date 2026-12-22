typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct SaveDisplayDrawTitledBoxScale {
    unsigned char pad_00[0x18];
    f32 field_18;
} SaveDisplayDrawTitledBoxScale;

typedef struct SaveDisplayDrawTitledBoxParent {
    unsigned char pad_00[0x24];
    SaveDisplayDrawTitledBoxScale *scale_24;
} SaveDisplayDrawTitledBoxParent;

typedef struct SaveDisplayDrawTitledBoxPayload24 {
    u8 mode;
} SaveDisplayDrawTitledBoxPayload24;

typedef struct SaveDisplayDrawTitledBoxPayload28 {
    f32 field_00;
    unsigned char pad_04[0x20];
    f32 field_24;
    f32 field_28;
    f32 field_2c;
    f32 field_30;
    f32 field_34;
    unsigned char pad_38[0x14];
    void *field_4c;
} SaveDisplayDrawTitledBoxPayload28;

typedef struct SaveDisplayDrawTitledBoxRecord {
    unsigned char pad_00[0x08];
    SaveDisplayDrawTitledBoxParent *parent_08;
    unsigned char pad_0c[0x0c];
    u8 flags_18;
    u8 state_19;
    unsigned char pad_1a[0x0a];
    SaveDisplayDrawTitledBoxPayload24 *payload_24;
    SaveDisplayDrawTitledBoxPayload28 *payload_28;
} SaveDisplayDrawTitledBoxRecord;

extern char save_titled_box_title_sprites[];
extern char save_titled_box_frame_sprite[];
extern char menu_resource_root[];
extern const f32 lbl_8034B6B4;
extern const f32 lbl_8034B6F8;
extern const f32 lbl_8034B714;
extern const f32 lbl_8034B778;

extern void panel_record_step(SaveDisplayDrawTitledBoxPayload28 *arg0);
extern void panel_record_update_corners(SaveDisplayDrawTitledBoxPayload28 *arg0);
extern void menu_sprites_draw_run(
    void *arg0,
    void *arg1,
    void *arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    void *arg6);
extern void text_queue_at_position(s32 arg0, s32 arg1, void *arg2);
extern void text_style_set_depth(f32 arg0);
extern f32 text_style_get_depth(void);
extern void text_style_set_colour(s32 arg0);
extern void text_colour_stack_pop(s32 arg0);
extern void text_colour_stack_push(void);

void save_display_draw_titled_box(SaveDisplayDrawTitledBoxRecord *self) {
    SaveDisplayDrawTitledBoxPayload28 *payload;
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
        panel_record_update_corners(self->payload_28);

        payload = self->payload_28;
        menu_sprites_draw_run(
            menu_resource_root + 8,
            save_titled_box_frame_sprite,
            (void *)1,
            payload->field_00,
            lbl_8034B6B4,
            lbl_8034B6B4,
            &payload->field_2c);

        payload = self->payload_28;
        menu_sprites_draw_run(
            menu_resource_root + 8,
            save_titled_box_title_sprites,
            (void *)3,
            payload->field_00,
            payload->field_34 * self->parent_08->scale_24->field_18,
            lbl_8034B6B4,
            &payload->field_24);

        saved = text_style_get_depth();
        payload = self->payload_28;
        y = lbl_8034B6F8 + payload->field_28;
        x = lbl_8034B778 + payload->field_24;
        if (payload->field_4c != 0) {
            text_colour_stack_push();
            text_style_set_colour(0xff201008);
            text_style_set_depth(lbl_8034B714 + self->payload_28->field_00);
            text_queue_at_position((s32)x, (s32)y, self->payload_28->field_4c);
            text_colour_stack_pop(1);
        }
        text_style_set_depth(saved);
        break;
    case 0xff:
        self->flags_18 |= 0x40;
        break;
    }
}
