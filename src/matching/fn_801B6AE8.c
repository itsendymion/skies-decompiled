typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct Fn801B6AE8Payload24 {
    u8 mode;
} Fn801B6AE8Payload24;

typedef struct Fn801B6AE8Payload28 {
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
    char unknown_50[4];
    u16 field_54;
    u16 field_56;
} Fn801B6AE8Payload28;

typedef struct Fn801B6AE8 {
    char unknown_00[0x18];
    u8 flags18;
    u8 state19;
    char unknown_1a[0xa];
    Fn801B6AE8Payload24 *payload24;
    Fn801B6AE8Payload28 *payload28;
    s32 field_2c;
} Fn801B6AE8;

extern const f32 lbl_8034B878;
extern const f32 lbl_8034B994;
extern const f32 lbl_8034B9AC;
extern const f32 lbl_8034B89C;
extern const f32 lbl_8034B8A4;

extern Fn801B6AE8 *task_create_after_parent(void *arg0, void (*callback)(Fn801B6AE8 *));
extern void *arena_allocate_counted_flagged_list0(s32 arg0, s32 arg1);
extern void panel_record_reset_to_upper(Fn801B6AE8Payload28 *arg0);

void shop_gold_window_task(Fn801B6AE8 *self);

Fn801B6AE8 *shop_gold_window_create(void *arg0) {
    Fn801B6AE8 *self;

    self = task_create_after_parent(arg0, shop_gold_window_task);
    self->payload24 = arena_allocate_counted_flagged_list0(1, 0x58);
    self->payload28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    self->payload24->mode = 0;

    self->payload28->field_40 = 0;
    self->payload28->field_00 = lbl_8034B994;
    self->payload28->field_04 = lbl_8034B89C;
    self->payload28->field_0c = lbl_8034B89C;
    self->payload28->field_08 = lbl_8034B9AC;
    self->payload28->field_10 = lbl_8034B9AC;
    self->payload28->field_1c = lbl_8034B8A4;
    self->payload28->field_20 = lbl_8034B8A4;
    self->payload28->field_34 = lbl_8034B878;
    panel_record_reset_to_upper(self->payload28);
    return self;
}
