typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct Fn801B6838Payload24 {
    u8 mode;
} Fn801B6838Payload24;

typedef struct Fn801B6838Payload28 {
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
} Fn801B6838Payload28;

typedef struct Fn801B6838 {
    char unknown_00[0x18];
    u8 flags18;
    u8 state19;
    char unknown_1a[0xa];
    Fn801B6838Payload24 *payload24;
    Fn801B6838Payload28 *payload28;
    s32 field_2c;
} Fn801B6838;

typedef struct Fn801B6838Entry {
    char unknown_00[0x4];
    void *field_04;
    char unknown_08[0x60];
} Fn801B6838Entry;

typedef struct Fn801B6838AlternateEntry {
    void *field_00;
    char unknown_04[0xc];
} Fn801B6838AlternateEntry;

extern u16 lbl_803473BC;
extern u8 lbl_803473BF;
extern Fn801B6838Entry shop_records[];
extern Fn801B6838AlternateEntry lbl_802ED218[];
extern const f32 lbl_8034B878;
extern const f32 lbl_8034B89C;
extern const f32 lbl_8034B8A4;
extern const f32 lbl_8034B8C8;
extern const f32 lbl_8034BA10;

extern Fn801B6838 *task_create_after_parent(
    void *owner,
    void (*callback)(Fn801B6838 *)
);
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void panel_record_reset_to_upper(Fn801B6838Payload28 *payload);
extern void shop_detail_window_task(Fn801B6838 *self);

Fn801B6838 *shop_create_detail_window(void *owner) {
    Fn801B6838 *self;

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

    if (lbl_803473BF == 0) {
        self->payload28->field_4c = shop_records[lbl_803473BC].field_04;
    } else {
        self->payload28->field_4c = lbl_802ED218[lbl_803473BC].field_00;
    }

    panel_record_reset_to_upper(self->payload28);
    return self;
}
