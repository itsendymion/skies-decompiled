typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct ShopPointDetailWindowAtItemPayload {
    f32 field_00;
} ShopPointDetailWindowAtItemPayload;

typedef struct ShopPointDetailWindowAtItemState {
    char pad_00[0x28];
    ShopPointDetailWindowAtItemPayload *payload;
} ShopPointDetailWindowAtItemState;

extern const f32 lbl_8034B8F4;
extern const f32 lbl_8034B9F4;

extern void panel_record_start_transition(void *payload, s16 duration, s16 target_id,
                        f32 target);
extern void panel_record_set_animation_state(void *payload, s16 duration, s16 target_id);
extern s16 item_category(s16 value);

void shop_point_detail_window_at_item(ShopPointDetailWindowAtItemState *self, u16 value) {
    u8 category;

    panel_record_start_transition(self->payload, 6, -1, lbl_8034B9F4);
    panel_record_set_animation_state(self->payload, 0xF, 0);
    *(f32 *)((char *)self->payload + 0x00) = lbl_8034B8F4;

    switch (item_category((s16)value)) {
    case 0:
    case 1:
    case 2:
        category = 0;
        break;
    case 5:
        category = 2;
        break;
    case 6:
        category = 1;
        break;
    case 3:
    case 4:
    case 7:
        category = 3;
        break;
    default:
        category = 4;
        break;
    }

    *(u16 *)((char *)self->payload + 0x52) = category;
    *(u16 *)((char *)self->payload + 0x56) = value;
}
