typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct SaveDisplayTextWindowTaskPayload24 {
    u8 mode;
} SaveDisplayTextWindowTaskPayload24;

typedef struct SaveDisplayTextWindowTaskPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    u8 pad_0c[0x28];
    f32 field_34;
    u8 pad_38[0x14];
    void *field_4c;
} SaveDisplayTextWindowTaskPayload28;

typedef struct SaveDisplayTextWindowTaskObject {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0a];
    SaveDisplayTextWindowTaskPayload24 *payload_24;
    SaveDisplayTextWindowTaskPayload28 *payload_28;
} SaveDisplayTextWindowTaskObject;

extern char menu_resource_root[];
extern char save_text_window_sprites[];
extern const f32 lbl_8034B6B4;
extern const f32 lbl_8034B70C;
extern const f32 lbl_8034B710;
extern const f32 lbl_8034B714;

extern void panel_record_step(SaveDisplayTextWindowTaskPayload28 *payload);
extern void menu_sprites_draw_run(
    void *arg0,
    void *arg1,
    void *arg2,
    f32 arg3,
    f32 arg4,
    f32 arg5,
    void *arg6);
extern void text_style_set_depth(f32 value);
extern f32 text_style_get_depth(void);
extern void text_style_set_colour(s32 color);
extern void text_colour_stack_pop(s32 amount);
extern void text_colour_stack_push(void);
extern void text_queue_at_position(s32 x, s32 y, void *text);

void save_display_text_window_task(SaveDisplayTextWindowTaskObject *self) {
    SaveDisplayTextWindowTaskPayload28 *payload;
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
            save_text_window_sprites,
            (void *)2,
            payload->field_00,
            payload->field_34,
            lbl_8034B6B4,
            &payload->field_04);

        saved = text_style_get_depth();
        payload = self->payload_28;
        y = lbl_8034B70C + payload->field_08;
        x = lbl_8034B710 + payload->field_04;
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
