typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct ShopTitledModeBoxCreatePoint {
    f32 x;
    f32 y;
} ShopTitledModeBoxCreatePoint;

typedef struct ShopTitledModeBoxCreatePayload24 {
    u8 mode;
    char pad_01[0x47];
    void (*callback_48)(void);
} ShopTitledModeBoxCreatePayload24;

typedef struct ShopTitledModeBoxCreatePayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    char pad_14[0x20];
    f32 field_34;
    f32 field_38;
    char pad_3c[0x4];
    u8 field_40;
    char pad_41[0x11];
    u16 field_52;
    u16 field_54;
    u16 field_56;
} ShopTitledModeBoxCreatePayload28;

typedef struct ShopTitledModeBoxCreateRecord {
    char pad_00[0x24];
    ShopTitledModeBoxCreatePayload24 *payload24;
    ShopTitledModeBoxCreatePayload28 *payload28;
    s32 field_2c;
} ShopTitledModeBoxCreateRecord;

extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8C4;
extern const ShopTitledModeBoxCreatePoint shop_mode_box_positions[];

extern ShopTitledModeBoxCreateRecord *task_create_after_parent(void *owner, void (*callback)(ShopTitledModeBoxCreateRecord *));
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void shop_draw_titled_mode_box(ShopTitledModeBoxCreateRecord *self);
extern void shop_draw_ship_item_stats(void);
extern void shop_draw_ship_part_stats(void);
extern void panel_record_reset_to_lower(ShopTitledModeBoxCreatePayload28 *payload);

ShopTitledModeBoxCreateRecord *shop_titled_mode_box_create(void *owner, u16 index, u16 flag, f32 value) {
    ShopTitledModeBoxCreateRecord *self;

    self = task_create_after_parent(owner, shop_draw_titled_mode_box);
    self->payload24 = arena_allocate_counted_flagged_list0(1, 0x58);
    self->payload28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    self->payload28->field_38 = lbl_8034B878;
    self->field_2c = 0;
    self->payload28->field_56 = index;
    self->payload28->field_54 = flag;
    self->payload28->field_40 = 0;
    self->payload28->field_34 = value;
    self->payload24->mode = 0;
    self->payload28->field_04 = lbl_8034B8C4;
    self->payload28->field_0c = lbl_8034B8C4;
    self->payload28->field_08 = shop_mode_box_positions[index].x;
    self->payload28->field_10 = shop_mode_box_positions[index].x;
    self->payload28->field_00 = shop_mode_box_positions[index].y;
    self->payload28->field_52 = 1;
    if (flag != 0) {
        self->payload24->callback_48 = shop_draw_ship_item_stats;
    } else {
        self->payload24->callback_48 = shop_draw_ship_part_stats;
    }
    panel_record_reset_to_lower(self->payload28);

    return self;
}
