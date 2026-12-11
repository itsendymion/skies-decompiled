typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct ShopEquipmentDetailWindowCreatePayload24 {
    u8 mode;
} ShopEquipmentDetailWindowCreatePayload24;

typedef struct ShopEquipmentDetailWindowCreatePayload28 {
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
} ShopEquipmentDetailWindowCreatePayload28;

typedef struct ShopEquipmentDetailWindowCreateTask {
    char pad_00[0x18];
    u8 flags18;
    u8 state19;
    char pad_1a[0xa];
    ShopEquipmentDetailWindowCreatePayload24 *payload24;
    ShopEquipmentDetailWindowCreatePayload28 *payload28;
    s32 field_2c;
} ShopEquipmentDetailWindowCreateTask;

extern const f32 lbl_8034B8B8;
extern const f32 lbl_8034BA0C;
extern const f32 lbl_8034B8A4;
extern const f32 lbl_8034B878;

extern ShopEquipmentDetailWindowCreateTask *task_create_after_parent(
    void *owner,
    void (*callback)(ShopEquipmentDetailWindowCreateTask *)
);
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void panel_record_reset_to_lower(ShopEquipmentDetailWindowCreatePayload28 *payload);
extern void shop_equipment_detail_window_task(ShopEquipmentDetailWindowCreateTask *task);

ShopEquipmentDetailWindowCreateTask *shop_equipment_detail_window_create(void *owner, f32 value) {
    ShopEquipmentDetailWindowCreateTask *task;

    task = task_create_after_parent(owner, shop_equipment_detail_window_task);
    task->payload24 = arena_allocate_counted_flagged_list0(1, 0x58);
    task->payload28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->field_2c = 0;
    task->payload24->mode = 0;
    task->payload28->field_40 = 0;
    task->payload28->field_04 = lbl_8034B8B8;
    task->payload28->field_0c = lbl_8034B8B8;
    task->payload28->field_08 = lbl_8034BA0C;
    task->payload28->field_10 = lbl_8034BA0C;
    task->payload28->field_1c = lbl_8034B8A4;
    task->payload28->field_20 = lbl_8034B8A4;
    task->payload28->field_34 = lbl_8034B878;
    task->payload28->field_00 = value;
    panel_record_reset_to_lower(task->payload28);

    return task;
}
