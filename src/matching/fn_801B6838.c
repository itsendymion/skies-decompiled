typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct ShopCreateDetailWindowPayload24 {
    u8 mode;
} ShopCreateDetailWindowPayload24;

typedef struct ShopCreateDetailWindowPayload28 {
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
    char unknown_50[0x4];
    u16 field_54;
    u16 field_56;
} ShopCreateDetailWindowPayload28;

typedef struct ShopCreateDetailWindowRecord {
    char unknown_00[0x18];
    u8 flags18;
    u8 state19;
    char unknown_1a[0xa];
    ShopCreateDetailWindowPayload24 *payload24;
    ShopCreateDetailWindowPayload28 *payload28;
    s32 field_2c;
} ShopCreateDetailWindowRecord;

typedef struct ShopCreateDetailWindowEntry {
    char unknown_00[0x4];
    void *field_04;
    char unknown_08[0x60];
} ShopCreateDetailWindowEntry;

typedef struct ShopCreateDetailWindowAlternateEntry {
    void *field_00;
    char unknown_04[0xc];
} ShopCreateDetailWindowAlternateEntry;

extern u16 shop_number;
extern u8 shop_kind;
extern ShopCreateDetailWindowEntry shop_records[];
extern ShopCreateDetailWindowAlternateEntry exchange_messages[];
extern const f32 lbl_8034B878;
extern const f32 lbl_8034B89C;
extern const f32 lbl_8034B8A4;
extern const f32 lbl_8034B8C8;
extern const f32 lbl_8034BA10;

extern ShopCreateDetailWindowRecord *task_create_after_parent(
    void *owner,
    void (*callback)(ShopCreateDetailWindowRecord *)
);
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void panel_record_reset_to_upper(ShopCreateDetailWindowPayload28 *payload);
extern void shop_detail_window_task(ShopCreateDetailWindowRecord *self);

ShopCreateDetailWindowRecord *shop_create_detail_window(void *owner) {
    ShopCreateDetailWindowRecord *self;

    self = task_create_after_parent(owner, shop_detail_window_task);
    self->payload24 = arena_allocate_counted_flagged_list0(1, 0x58);
    self->payload28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    self->payload24->mode = 0;
    self->payload28->field_40 = 0;
    self->payload28->field_00 = lbl_8034BA10;
    self->payload28->field_04 = lbl_8034B89C;
    self->payload28->field_0c = lbl_8034B89C;
    self->payload28->field_08 = lbl_8034B8C8;
    self->payload28->field_10 = lbl_8034B8C8;
    self->payload28->field_1c = lbl_8034B8A4;
    self->payload28->field_20 = lbl_8034B8A4;
    self->payload28->field_34 = lbl_8034B878;

    if (shop_kind == 0) {
        self->payload28->field_4c = shop_records[shop_number].field_04;
    } else {
        self->payload28->field_4c = exchange_messages[shop_number].field_00;
    }

    panel_record_reset_to_upper(self->payload28);
    return self;
}
