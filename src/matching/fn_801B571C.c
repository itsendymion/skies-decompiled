typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;

typedef struct ShopStatComparisonSetItemPayload24 {
    u8 pad_00[0x10];
    s32 field_10;
} ShopStatComparisonSetItemPayload24;

typedef struct ShopStatComparisonSetItemPayload28 {
    u8 pad_00[0x52];
    u16 field_52;
    u8 pad_54[2];
    u16 field_56;
} ShopStatComparisonSetItemPayload28;

typedef struct ShopStatComparisonSetItemState {
    u8 pad_00[0x24];
    ShopStatComparisonSetItemPayload24 *payload24;
    ShopStatComparisonSetItemPayload28 *payload28;
} ShopStatComparisonSetItemState;

extern s32 panel_record_is_animating(ShopStatComparisonSetItemPayload28 *payload);
extern void panel_record_finish_animation(ShopStatComparisonSetItemPayload28 *payload);
extern s16 item_category(s16 value);

void shop_stat_comparison_set_item(ShopStatComparisonSetItemState *self, u16 value) {
    u8 category;

    if (panel_record_is_animating(self->payload28) != 0) {
        panel_record_finish_animation(self->payload28);
    }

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

    if (self->payload28->field_52 != category) {
        self->payload24->field_10 = 0;
    }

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

    self->payload28->field_52 = category;
    self->payload28->field_56 = value;
}
