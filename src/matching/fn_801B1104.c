typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct ShopItemCountLineCreatePayload24 {
    u8 mode;
} ShopItemCountLineCreatePayload24;

typedef struct ShopItemCountLineCreatePayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u8 pad_14[0x20];
    f32 field_34;
    f32 field_38;
    u8 pad_3c[0x10];
    void *field_4c;
    u8 pad_50[0x2];
    u16 field_52;
    u16 field_54;
} ShopItemCountLineCreatePayload28;

typedef struct ShopItemCountLineCreateTask {
    u8 pad_00[0x24];
    ShopItemCountLineCreatePayload24 *payload24;
    ShopItemCountLineCreatePayload28 *payload28;
    void *field_2c;
} ShopItemCountLineCreateTask;

typedef struct ShopItemCountLineCreateEntry {
    u8 pad_00[0x6];
    u16 value_06;
} ShopItemCountLineCreateEntry;

typedef struct ShopItemCountLineCreateRoot {
    u8 pad_00[0x24];
    ShopItemCountLineCreateEntry *entries;
} ShopItemCountLineCreateRoot;

extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8C4;
extern const f32 lbl_8034B8C8;
extern const f32 lbl_8034B988;
extern ShopItemCountLineCreateRoot *shop_screen_task;

extern ShopItemCountLineCreateTask *task_create_after_parent(
    ShopItemCountLineCreateTask *parent,
    void (*callback)(ShopItemCountLineCreateTask *)
);
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void *item_data_row(s16 value);
extern void panel_record_reset_to_lower(ShopItemCountLineCreatePayload28 *payload);
extern void shop_item_count_line_task(ShopItemCountLineCreateTask *task);

ShopItemCountLineCreateTask *shop_item_count_line_create(ShopItemCountLineCreateTask *parent) {
    ShopItemCountLineCreateTask *task;

    task = task_create_after_parent(parent, shop_item_count_line_task);
    task->payload24 = arena_allocate_counted_flagged_list0(1, 0x58);
    task->payload28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->payload28->field_38 = lbl_8034B878;
    task->payload28->field_34 = lbl_8034B878;
    task->field_2c = 0;
    task->payload28->field_54 = 0;
    task->payload24->mode = 0;
    task->payload28->field_04 = lbl_8034B8C4;
    task->payload28->field_0c = lbl_8034B8C4;
    task->payload28->field_08 = lbl_8034B8C8;
    task->payload28->field_10 = lbl_8034B8C8;
    task->payload28->field_00 = lbl_8034B988;
    task->payload28->field_52 = 0;
    task->payload28->field_4c = item_data_row(
        (s16)shop_screen_task->entries->value_06
    );
    panel_record_reset_to_lower(task->payload28);

    return task;
}
