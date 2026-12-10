typedef signed int s32;
typedef float f32;

typedef struct Fn801B0B2CPayload {
    unsigned char pad_00[0x24];
    f32 field_24;
    f32 field_28;
    unsigned char pad_2c[0x20];
    void *field_4c;
} Fn801B0B2CPayload;

typedef struct Fn801B0B2C {
    unsigned char pad_00[0x28];
    Fn801B0B2CPayload *payload_28;
} Fn801B0B2C;

extern const f32 lbl_8034B8B0;
extern const f32 lbl_8034B96C;

extern void text_queue_at_position(s32 arg0, s32 arg1, void *arg2);
extern void text_style_set_colour(s32 arg0);

void shop_draw_panel_caption(Fn801B0B2C *self) {
    Fn801B0B2CPayload *payload;

    text_style_set_colour(0xff201008);
    payload = self->payload_28;
    text_queue_at_position(
        (s32)(lbl_8034B96C + payload->field_24),
        (s32)(lbl_8034B8B0 + payload->field_28),
        payload->field_4c);
}
