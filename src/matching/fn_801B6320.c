typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct Fn801B6320Task Fn801B6320Task;

typedef struct Fn801B6320Payload24 {
    u8 mode;
} Fn801B6320Payload24;

typedef struct Fn801B6320Payload28 {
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
    u8 pad_38[0x08];
    u8 field_40;
} Fn801B6320Payload28;

struct Fn801B6320Task {
    u8 pad_00[0x24];
    Fn801B6320Payload24 *payload24;
    Fn801B6320Payload28 *payload28;
    s32 field_2c;
};

extern const f32 lbl_8034B878;
extern const f32 lbl_8034B8A4;
extern const f32 lbl_8034B8B8;
extern const f32 lbl_8034BA0C;

extern Fn801B6320Task *task_create_after_parent(
    void *parent,
    void (*callback)(Fn801B6320Task *)
);
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void shop_text_window_task(Fn801B6320Task *task);
extern void panel_record_reset_to_lower(Fn801B6320Payload28 *payload);

Fn801B6320Task *shop_text_window_create(void *parent, f32 value) {
    Fn801B6320Task *task;

    task = task_create_after_parent(parent, shop_text_window_task);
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
