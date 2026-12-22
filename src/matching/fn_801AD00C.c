typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ShopEquipmentComparisonCreatePayload24 {
    u8 mode;
} ShopEquipmentComparisonCreatePayload24;

typedef struct ShopEquipmentComparisonCreatePayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u8 pad_14[0x1c];
    f32 field_30;
    f32 field_34;
    f32 field_38;
    u8 pad_3c[0x04];
    u8 field_40;
    u8 pad_41[0x11];
    u16 field_52;
    u16 field_54;
    u16 field_56;
} ShopEquipmentComparisonCreatePayload28;

typedef struct ShopEquipmentComparisonCreateTask {
    u8 pad_00[0x24];
    ShopEquipmentComparisonCreatePayload24 *payload_24;
    ShopEquipmentComparisonCreatePayload28 *payload_28;
    ShopEquipmentComparisonCreatePayload28 *payload_2c;
} ShopEquipmentComparisonCreateTask;

extern const f32 equipment_comparison_first_rows[];
extern const f32 equipment_comparison_second_rows[];
extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8E4;
extern const f32 lbl_8034B8F0;
extern const f32 lbl_8034B8F4;
extern const f32 lbl_8034B8F8;
extern const f32 lbl_8034B8FC;
extern const f32 lbl_8034B900;

extern void shop_equipment_comparison_task(ShopEquipmentComparisonCreateTask *task);
extern ShopEquipmentComparisonCreateTask *task_create_after_parent(
    void *owner,
    void (*callback)(ShopEquipmentComparisonCreateTask *task)
);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern void panel_record_reset_to_lower(ShopEquipmentComparisonCreatePayload28 *payload);

ShopEquipmentComparisonCreateTask *shop_equipment_comparison_create(void *owner, u8 mode, u16 selector) {
    ShopEquipmentComparisonCreateTask *task = task_create_after_parent(owner, shop_equipment_comparison_task);
    u8 index = mode;

    task->payload_24 = arena_allocate_counted_flagged_list0(1, 0x58);
    task->payload_28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->payload_28->field_40 = 0;
    task->payload_28->field_04 = lbl_8034B8E4;
    task->payload_28->field_0c = lbl_8034B8E4;
    task->payload_28->field_08 = equipment_comparison_first_rows[index];
    task->payload_28->field_10 = equipment_comparison_first_rows[index];
    panel_record_reset_to_lower(task->payload_28);

    task->payload_28->field_00 = (mode == 0)
                                     ? lbl_8034B8F0
                                     : lbl_8034B8F4;
    task->payload_28->field_34 = (mode & 1) == 0
                                     ? lbl_8034B8F8
                                     : lbl_8034B878;
    task->payload_28->field_38 = lbl_8034B878;
    task->payload_28->field_52 = 1;
    task->payload_28->field_54 = mode;
    task->payload_28->field_56 = selector;

    task->payload_2c = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->payload_2c->field_40 = 0;
    task->payload_2c->field_04 = lbl_8034B8E4;
    task->payload_2c->field_0c = lbl_8034B8E4;
    task->payload_2c->field_08 = equipment_comparison_second_rows[index];
    task->payload_2c->field_10 = equipment_comparison_second_rows[index];
    panel_record_reset_to_lower(task->payload_2c);

    task->payload_2c->field_00 = (mode == 0)
                                     ? lbl_8034B8FC
                                     : lbl_8034B900;
    task->payload_2c->field_34 = (mode & 1) == 0
                                     ? lbl_8034B8F8
                                     : lbl_8034B878;
    task->payload_2c->field_38 = lbl_8034B878;
    task->payload_2c->field_52 = 1;
    task->payload_2c->field_54 = mode;

    task->payload_24->mode = 0;
    return task;
}
