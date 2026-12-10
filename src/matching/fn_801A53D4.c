typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801A53D4Payload24 {
    u8 field_00;
} Fn801A53D4Payload24;

typedef struct Fn801A53D4Payload28 {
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
} Fn801A53D4Payload28;

typedef struct Fn801A53D4Task {
    u8 pad_00[0x24];
    Fn801A53D4Payload24 *payload_24;
    Fn801A53D4Payload28 *payload_28;
} Fn801A53D4Task;

typedef struct Fn801A53D4Entry {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    f32 field_14;
} Fn801A53D4Entry;

extern const Fn801A53D4Entry lbl_802B690C[];

extern void save_display_draw_six_item_row(Fn801A53D4Task *task);
extern Fn801A53D4Task *task_create_after_parent(void *owner, void (*callback)(Fn801A53D4Task *task));
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);

Fn801A53D4Task *save_display_slot_row_create(void *owner, u16 value) {
    Fn801A53D4Task *task = task_create_after_parent(owner, save_display_draw_six_item_row);

    task->payload_24 = arena_allocate_counted_flagged_list0(1, 0x58);
    task->payload_28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    task->payload_24->field_00 = 0;
    task->payload_28->field_40 = 0;
    task->payload_28->field_54 = value;
    task->payload_28->field_00 = lbl_802B690C[value].field_10;
    task->payload_28->field_0c = task->payload_28->field_04 = lbl_802B690C[value].field_00;
    task->payload_28->field_10 = task->payload_28->field_08 = lbl_802B690C[value].field_04;
    task->payload_28->field_34 = lbl_802B690C[value].field_14;
    return task;
}
