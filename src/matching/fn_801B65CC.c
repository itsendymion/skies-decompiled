typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct ShopDescriptionWindowCreatePair {
    void *data;
    f32 offset;
} ShopDescriptionWindowCreatePair;

typedef struct ShopDescriptionWindowCreatePayload24 {
    u8 mode;
} ShopDescriptionWindowCreatePayload24;

typedef struct ShopDescriptionWindowCreatePayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    char pad_14[0x8];
    f32 field_1c;
    f32 field_20;
    char pad_24[0x10];
    f32 field_34;
    char pad_38[0x8];
    u8 field_40;
    char pad_41[0xb];
    void *field_4c;
    char pad_50[0x4];
    u16 field_54;
    u16 field_56;
} ShopDescriptionWindowCreatePayload28;

typedef struct ShopDescriptionWindowCreateRecord {
    char pad_00[0x18];
    u8 flags18;
    u8 state19;
    char pad_1a[0xa];
    ShopDescriptionWindowCreatePayload24 *payload24;
    ShopDescriptionWindowCreatePayload28 *payload28;
    s32 field_2c;
} ShopDescriptionWindowCreateRecord;

extern const f32 lbl_8034B878;
extern const f32 lbl_8034B89C;
extern const f32 lbl_8034B8A4;
extern const f32 lbl_802B8EDC[];
extern ShopDescriptionWindowCreatePair shop_mode_buttons[];

extern ShopDescriptionWindowCreateRecord *task_create_after_parent(
    void *owner,
    void (*callback)(ShopDescriptionWindowCreateRecord *)
);
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void shop_description_window_task(ShopDescriptionWindowCreateRecord *self);
extern void panel_record_reset_to_lower(ShopDescriptionWindowCreatePayload28 *payload);

ShopDescriptionWindowCreateRecord *shop_description_window_create(void *owner, u16 index, f32 value) {
    ShopDescriptionWindowCreateRecord *self;

    self = task_create_after_parent(owner, shop_description_window_task);
    self->payload24 = arena_allocate_counted_flagged_list0(1, 0x58);
    self->payload28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    self->field_2c = 0;
    self->field_2c = 0;
    self->payload28->field_54 = index;
    self->payload24->mode = 0;
    self->payload28->field_40 = 1;
    self->payload28->field_04 = lbl_8034B89C;
    self->payload28->field_0c = lbl_8034B89C;
    self->payload28->field_08 = value;
    self->payload28->field_10 = value;
    self->payload28->field_00 = lbl_802B8EDC[index];
    self->payload28->field_1c = lbl_8034B8A4;
    self->payload28->field_20 = lbl_8034B8A4;
    self->payload28->field_34 = lbl_8034B878;
    self->payload28->field_4c = shop_mode_buttons[index].data;
    self->payload28->field_56 = index;
    panel_record_reset_to_lower(self->payload28);

    return self;
}
