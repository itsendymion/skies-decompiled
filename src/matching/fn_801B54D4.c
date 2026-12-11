typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef float f32;

typedef struct ShopStatComparisonCreatePayload24 {
    u8 mode;
    u8 pad_01[3];
    u16 field_04;
    u8 pad_06[2];
    s32 field_08;
    s32 field_0c;
    s32 field_10;
} ShopStatComparisonCreatePayload24;

typedef struct ShopStatComparisonCreatePayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u8 pad_14[0x20];
    f32 field_34;
    f32 field_38;
    u8 pad_3c[4];
    u8 field_40;
    u8 pad_41[0x11];
    u16 field_52;
    u16 field_54;
} ShopStatComparisonCreatePayload28;

typedef struct ShopStatComparisonCreateTask {
    u8 pad_00[0x24];
    ShopStatComparisonCreatePayload24 *payload24;
    ShopStatComparisonCreatePayload28 *payload28;
    ShopStatComparisonCreatePayload28 *payload2c;
    u8 pad_30[0x0c];
    void *payload3c;
} ShopStatComparisonCreateTask;

extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8F4;
extern const f32 lbl_8034B900;
extern const f32 lbl_8034B9EC;
extern const f32 lbl_8034B9F0;

extern ShopStatComparisonCreateTask *task_create_after_parent(
    ShopStatComparisonCreateTask *parent,
    void (*callback)(ShopStatComparisonCreateTask *)
);
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void shop_stat_comparison_task(ShopStatComparisonCreateTask *task);
extern void panel_record_reset_to_lower(ShopStatComparisonCreatePayload28 *payload);

ShopStatComparisonCreateTask *shop_stat_comparison_create(ShopStatComparisonCreateTask *parent) {
    ShopStatComparisonCreateTask *task;

    task = task_create_after_parent(parent, shop_stat_comparison_task);
    task->payload24 = arena_allocate_counted_flagged_list0(1, 0x58);
    task->payload28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->payload2c = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->payload3c = arena_allocate_counted_flagged_list0(1, 0x9c);

    task->payload24->mode = 0;
    task->payload24->field_04 = 0;
    task->payload2c->field_54 = 0;
    task->payload28->field_54 = 0;
    task->payload2c->field_52 = 4;
    task->payload28->field_52 = 4;
    task->payload28->field_00 = lbl_8034B8F4;
    task->payload2c->field_00 = lbl_8034B900;
    task->payload2c->field_40 = 0;
    task->payload28->field_40 = 0;
    task->payload2c->field_34 = lbl_8034B878;
    task->payload2c->field_38 = lbl_8034B878;
    task->payload28->field_34 = lbl_8034B878;
    task->payload28->field_38 = lbl_8034B878;
    task->payload2c->field_04 = lbl_8034B9EC;
    task->payload2c->field_0c = lbl_8034B9EC;
    task->payload28->field_04 = lbl_8034B9EC;
    task->payload28->field_0c = lbl_8034B9EC;
    task->payload2c->field_08 = lbl_8034B9F0;
    task->payload2c->field_10 = lbl_8034B9F0;
    task->payload28->field_08 = lbl_8034B9F0;
    task->payload28->field_10 = lbl_8034B9F0;
    panel_record_reset_to_lower(task->payload28);

    task->payload24->field_08 = -1;
    task->payload24->field_0c = 0;
    task->payload24->field_10 = 0;

    return task;
}
