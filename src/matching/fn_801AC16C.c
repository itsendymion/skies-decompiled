typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct DiscoveryDetailWindowTaskPayload24 {
    u8 mode;
} DiscoveryDetailWindowTaskPayload24;

typedef struct DiscoveryDetailWindowTaskPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    u8 pad_0c[0x18];
    f32 field_24;
    f32 field_28;
    f32 field_2c;
    u8 pad_30[0x04];
    f32 field_34;
    f32 field_38;
    u8 pad_3c[0x10];
    void *field_4c;
} DiscoveryDetailWindowTaskPayload28;

typedef struct DiscoveryDetailWindowTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1a[0x0a];
    DiscoveryDetailWindowTaskPayload24 *payload_24;
    DiscoveryDetailWindowTaskPayload28 *payload_28;
    s32 field_2c;
} DiscoveryDetailWindowTaskTask;

extern char menu_resource_root[];
extern char discovery_detail_sprites[];
extern char discovery_detail_second_sprite[];
extern const f32 lbl_8034B878;
extern const f32 lbl_8034B894;
extern const f32 lbl_8034B898;
extern const f32 lbl_8034B8B4;

extern void panel_record_step(DiscoveryDetailWindowTaskPayload28 *payload);
extern void panel_record_update_corners(DiscoveryDetailWindowTaskPayload28 *payload);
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
extern void text_style_set_colour(s32 value);
extern void text_colour_stack_pop(s32 amount);
extern void text_colour_stack_push(void);
extern void text_queue_at_position(s32 x, s32 y, void *text);

void discovery_detail_window_task(DiscoveryDetailWindowTaskTask *self) {
    DiscoveryDetailWindowTaskPayload28 *payload;
    f32 saved;
    s32 x;
    s32 y;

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
            discovery_detail_sprites,
            (void *)3,
            payload->field_00,
            lbl_8034B878,
            lbl_8034B878,
            &payload->field_24);

        payload = self->payload_28;
        menu_sprites_draw_run(
            menu_resource_root + 8,
            discovery_detail_second_sprite,
            (void *)1,
            payload->field_00,
            lbl_8034B878,
            lbl_8034B878,
            &payload->field_2c);

        saved = text_style_get_depth();
        text_colour_stack_push();
        text_style_set_colour(0xff201008);
        text_style_set_depth(lbl_8034B8B4 + self->payload_28->field_00);
        payload = self->payload_28;
        if (payload->field_4c != 0) {
            x = (s32)(lbl_8034B894 + payload->field_24);
            y = (s32)(lbl_8034B898 + payload->field_28);
            text_queue_at_position(x, y, payload->field_4c);
        }
        text_colour_stack_pop(1);
        text_style_set_depth(saved);
        break;
    case 0xff:
        panel_record_empty_stub();
        self->flags_18 |= 0x40;
        break;
    }
}
