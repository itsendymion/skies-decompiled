typedef signed int s32;
typedef float f32;

typedef struct ShopDrawPanelCaptionPayload {
    unsigned char pad_00[0x24];
    f32 field_24;
    f32 field_28;
    unsigned char pad_2c[0x20];
    void *field_4c;
} ShopDrawPanelCaptionPayload;

typedef struct ShopDrawPanelCaptionRecord {
    unsigned char pad_00[0x28];
    ShopDrawPanelCaptionPayload *payload_28;
} ShopDrawPanelCaptionRecord;

extern const f32 lbl_8034B8B0;
extern const f32 lbl_8034B96C;

extern void text_queue_at_position(s32 arg0, s32 arg1, void *arg2);
extern void text_style_set_colour(s32 arg0);

void shop_draw_panel_caption(ShopDrawPanelCaptionRecord *self) {
    ShopDrawPanelCaptionPayload *payload;

    text_style_set_colour(0xff201008);
    payload = self->payload_28;
    text_queue_at_position(
        (s32)(lbl_8034B96C + payload->field_24),
        (s32)(lbl_8034B8B0 + payload->field_28),
        payload->field_4c);
}
