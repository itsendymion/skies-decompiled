typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801ACD38Payload24 {
    u8 field_00;
    u8 pad_01[0x07];
    u32 field_08;
} Fn801ACD38Payload24;

typedef struct Fn801ACD38Payload28 {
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
} Fn801ACD38Payload28;

typedef struct Fn801ACD38Payload30 {
    u8 pad_00[0x18];
    u16 field_18;
    u16 field_1a;
    u8 pad_1c[0x02];
    u8 field_1e;
    u8 field_1f;
} Fn801ACD38Payload30;

typedef struct Fn801ACD38Task {
    u8 pad_00[0x24];
    Fn801ACD38Payload24 *payload_24;
    Fn801ACD38Payload28 *payload_28;
    u32 field_2c;
    Fn801ACD38Payload30 *payload_30;
    u8 pad_34[0x04];
    void *payload_38;
} Fn801ACD38Task;

extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8A4;
extern const f32 lbl_8034B8E4;
extern const f32 lbl_8034B8E8;
extern const f32 lbl_8034B8EC;

extern void discovery_list_window_task(Fn801ACD38Task *task);
extern Fn801ACD38Task *task_create_after_parent(
    void *owner,
    void (*callback)(Fn801ACD38Task *task)
);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern void panel_record_reset_to_lower(Fn801ACD38Payload28 *payload);

Fn801ACD38Task *discovery_list_window_create(void *owner, u16 value) {
    Fn801ACD38Task *task = task_create_after_parent(owner, discovery_list_window_task);

    task->payload_24 = arena_allocate_counted_flagged_list0(1, 0x58);
    task->payload_28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->payload_30 = arena_allocate_counted_flagged_list0(1, 0x20);
    task->payload_38 = arena_allocate_counted_flagged_list0(1, 0x18);
    task->field_2c = 0;
    task->payload_24->field_08 = value;
    task->payload_30->field_1e = 4;
    task->payload_30->field_1f = 3;
    task->payload_30->field_18 = 0;
    task->payload_30->field_1a = 0;
    task->payload_28->field_40 = 0;
    task->payload_24->field_00 = 0;
    task->payload_28->field_04 = lbl_8034B8E4;
    task->payload_28->field_0c = lbl_8034B8E4;
    task->payload_28->field_08 = lbl_8034B8E8;
    task->payload_28->field_10 = lbl_8034B8E8;
    task->payload_28->field_1c = lbl_8034B8A4;
    task->payload_28->field_20 = lbl_8034B8A4;
    task->payload_28->field_38 = lbl_8034B878;
    task->payload_28->field_34 = lbl_8034B878;
    task->payload_28->field_00 = lbl_8034B8EC;
    panel_record_reset_to_lower(task->payload_28);

    return task;
}
