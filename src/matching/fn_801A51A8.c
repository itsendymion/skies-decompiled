typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct SaveDisplayCreateSiblingTaskPayload24 {
    u8 field_00;
} SaveDisplayCreateSiblingTaskPayload24;

typedef struct SaveDisplayCreateSiblingTaskPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    unsigned char pad_14[0x08];
    f32 field_1c;
    f32 field_20;
    unsigned char pad_24[0x10];
    f32 field_34;
    unsigned char pad_38[0x08];
    u8 field_40;
    unsigned char pad_41[0x0B];
    void *field_4c;
} SaveDisplayCreateSiblingTaskPayload28;

typedef struct SaveDisplayCreateSiblingTaskObject {
    unsigned char pad_00[0x24];
    SaveDisplayCreateSiblingTaskPayload24 *payload_24;
    SaveDisplayCreateSiblingTaskPayload28 *payload_28;
} SaveDisplayCreateSiblingTaskObject;

extern const f32 lbl_8034B6B4;
extern const f32 lbl_8034B6EC;
extern const f32 lbl_8034B700;
extern const f32 lbl_8034B704;
extern const f32 lbl_8034B708;

extern void save_display_text_window_task(SaveDisplayCreateSiblingTaskObject *object);
extern SaveDisplayCreateSiblingTaskObject *task_create_after_parent(
    void *owner,
    void (*callback)(SaveDisplayCreateSiblingTaskObject *)
);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);

SaveDisplayCreateSiblingTaskObject *save_display_create_sibling_task(void *owner) {
    SaveDisplayCreateSiblingTaskObject *object = task_create_after_parent(owner, save_display_text_window_task);

    object->payload_24 = arena_allocate_counted_flagged_list0(1, 0x58);
    object->payload_28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    object->payload_24->field_00 = 0;
    object->payload_28->field_40 = 0;
    object->payload_28->field_00 = lbl_8034B700;
    object->payload_28->field_04 = lbl_8034B704;
    object->payload_28->field_0c = lbl_8034B704;
    object->payload_28->field_08 = lbl_8034B708;
    object->payload_28->field_10 = lbl_8034B708;
    object->payload_28->field_1c = lbl_8034B6EC;
    object->payload_28->field_20 = lbl_8034B6EC;
    object->payload_28->field_34 = lbl_8034B6B4;
    object->payload_28->field_4c = 0;

    return object;
}
