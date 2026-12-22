typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct SaveDisplayCreateThreeItemTaskPayload24 {
    u8 field_00;
} SaveDisplayCreateThreeItemTaskPayload24;

typedef struct SaveDisplayCreateThreeItemTaskPayload28 {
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
    u8 pad_41[0x0B];
    const char *field_4c;
    u8 pad_50[0x04];
    u16 field_54;
} SaveDisplayCreateThreeItemTaskPayload28;

typedef struct SaveDisplayCreateThreeItemTaskObject {
    u8 pad_00[0x24];
    SaveDisplayCreateThreeItemTaskPayload24 *payload_24;
    SaveDisplayCreateThreeItemTaskPayload28 *payload_28;
} SaveDisplayCreateThreeItemTaskObject;

extern const f32 lbl_8034B6B4;
extern const f32 lbl_8034B710;
extern const f32 lbl_8034B740;
extern const f32 lbl_8034B750;
extern const f32 lbl_8034B780;
extern const f32 lbl_8034B79C;
__declspec(section ".sdata") extern const char save_box_help_text0[];
__declspec(section ".sdata") extern const char save_box_help_text1[];

extern void save_display_draw_three_item_box(SaveDisplayCreateThreeItemTaskObject *object);
extern SaveDisplayCreateThreeItemTaskObject *task_create_after_parent(
    void *owner,
    void (*callback)(SaveDisplayCreateThreeItemTaskObject *)
);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);

SaveDisplayCreateThreeItemTaskObject *save_display_create_three_item_task(void *owner, u16 selector) {
    SaveDisplayCreateThreeItemTaskObject *object = task_create_after_parent(owner, save_display_draw_three_item_box);

    object->payload_24 = arena_allocate_counted_flagged_list0(1, 0x58);
    object->payload_28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    object->payload_24->field_00 = 0;
    object->payload_28->field_40 = 0;
    object->payload_28->field_00 = lbl_8034B79C;
    object->payload_28->field_04 = lbl_8034B780;
    object->payload_28->field_0c = lbl_8034B780;
    object->payload_28->field_08 = lbl_8034B740;
    object->payload_28->field_10 = lbl_8034B740;
    object->payload_28->field_1c = lbl_8034B750;
    object->payload_28->field_20 = lbl_8034B710;
    object->payload_28->field_34 = lbl_8034B6B4;
    object->payload_28->field_54 = selector;

    if (selector == 0) {
        object->payload_28->field_4c = save_box_help_text0;
    } else {
        object->payload_28->field_4c = save_box_help_text1;
    }

    return object;
}
