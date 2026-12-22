typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct SaveDisplaySlotRowCreatePayload24 {
    u8 field_00;
} SaveDisplaySlotRowCreatePayload24;

typedef struct SaveDisplaySlotRowCreatePayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u8 pad_14[0x20];
    f32 field_34;
    u8 pad_38[0x08];
    u8 field_40;
    u8 pad_41[0x13];
    u16 field_54;
} SaveDisplaySlotRowCreatePayload28;

typedef struct SaveDisplaySlotRowCreateTask {
    u8 pad_00[0x24];
    SaveDisplaySlotRowCreatePayload24 *payload_24;
    SaveDisplaySlotRowCreatePayload28 *payload_28;
} SaveDisplaySlotRowCreateTask;

typedef struct SaveDisplaySlotRowCreateEntry {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    f32 field_14;
} SaveDisplaySlotRowCreateEntry;

extern const SaveDisplaySlotRowCreateEntry save_slot_row_layouts[];

extern void save_display_draw_six_item_row(SaveDisplaySlotRowCreateTask *task);
extern SaveDisplaySlotRowCreateTask *task_create_after_parent(void *owner, void (*callback)(SaveDisplaySlotRowCreateTask *task));
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);

SaveDisplaySlotRowCreateTask *save_display_slot_row_create(void *owner, u16 value) {
    SaveDisplaySlotRowCreateTask *task = task_create_after_parent(owner, save_display_draw_six_item_row);

    task->payload_24 = arena_allocate_counted_flagged_list0(1, 0x58);
    task->payload_28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->payload_24->field_00 = 0;
    task->payload_28->field_40 = 0;
    task->payload_28->field_54 = value;
    task->payload_28->field_00 = save_slot_row_layouts[value].field_10;
    task->payload_28->field_0c = task->payload_28->field_04 = save_slot_row_layouts[value].field_00;
    task->payload_28->field_10 = task->payload_28->field_08 = save_slot_row_layouts[value].field_04;
    task->payload_28->field_34 = save_slot_row_layouts[value].field_14;
    return task;
}
