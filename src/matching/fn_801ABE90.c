typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801ABE90Payload24 {
    u8 field_00;
} Fn801ABE90Payload24;

typedef struct Fn801ABE90Payload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u8 pad_14[0x08];
    f32 field_1c;
    f32 field_20;
    u8 pad_24[0x10];
    f32 field_34;
    f32 field_38;
    u8 pad_3c[0x04];
    u8 field_40;
} Fn801ABE90Payload28;

typedef struct Fn801ABE90Task {
    u8 pad_00[0x24];
    Fn801ABE90Payload24 *payload_24;
    Fn801ABE90Payload28 *payload_28;
    u32 field_2c;
} Fn801ABE90Task;

extern const f32 lbl_8034B878;
extern const f32 lbl_8034B89C;
extern const f32 lbl_8034B8A0;
extern const f32 lbl_8034B8A4;
extern const f32 lbl_8034B8A8;

extern void shop_label_window_task(Fn801ABE90Task *task);
extern Fn801ABE90Task *task_create_after_parent(
    void *owner,
    void (*callback)(Fn801ABE90Task *)
);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern void panel_record_reset_to_lower(Fn801ABE90Payload28 *payload);
extern void panel_record_update_corners(Fn801ABE90Payload28 *payload);

Fn801ABE90Task *shop_label_window_create(void *owner) {
    Fn801ABE90Task *task = task_create_after_parent(owner, shop_label_window_task);

    task->payload_24 = arena_allocate_counted_flagged_list0(1, 0x58);
    task->payload_28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->payload_28->field_40 = 0;
    task->payload_24->field_00 = 0;
    task->payload_28->field_04 = lbl_8034B89C;
    task->payload_28->field_0c = lbl_8034B89C;
    task->payload_28->field_08 = lbl_8034B8A0;
    task->payload_28->field_10 = lbl_8034B8A0;
    task->payload_28->field_1c = lbl_8034B8A4;
    task->payload_28->field_20 = lbl_8034B8A4;
    task->payload_28->field_38 = lbl_8034B878;
    task->payload_28->field_34 = lbl_8034B878;
    task->payload_28->field_00 = lbl_8034B8A8;
    task->field_2c = 0;
    panel_record_reset_to_lower(task->payload_28);
    panel_record_update_corners(task->payload_28);

    return task;
}
