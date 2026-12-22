typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct SaveDisplayCreateChoiceBoxTaskPayload24 {
    u8 field_00;
} SaveDisplayCreateChoiceBoxTaskPayload24;

typedef struct SaveDisplayCreateChoiceBoxTaskPayload28 {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
    u8 pad_14[0x20];
    f32 field_34;
    u8 pad_38[0x08];
    u8 field_40;
    u8 pad_41[0x0B];
    const char *field_4c;
    u8 pad_50[0x04];
    u16 field_54;
} SaveDisplayCreateChoiceBoxTaskPayload28;

typedef struct SaveDisplayCreateChoiceBoxTaskObject {
    u8 pad_00[0x24];
    SaveDisplayCreateChoiceBoxTaskPayload24 *payload_24;
    SaveDisplayCreateChoiceBoxTaskPayload28 *payload_28;
} SaveDisplayCreateChoiceBoxTaskObject;

extern const f32 lbl_8034B6B4;
extern const f32 lbl_8034B77C;
extern const f32 lbl_8034B780;
extern const f32 lbl_8034B784;
extern const f32 lbl_8034B788;
extern const f32 lbl_8034B78C;
__declspec(section ".sdata") extern const char save_choice_text_upper[];
__declspec(section ".sdata") extern const char save_choice_text_lower[];

extern void save_display_draw_choice_box(SaveDisplayCreateChoiceBoxTaskObject *object);
extern SaveDisplayCreateChoiceBoxTaskObject *task_create_after_parent(
    void *owner,
    void (*callback)(SaveDisplayCreateChoiceBoxTaskObject *)
);
extern void *arena_allocate_counted_flagged_list0(u32 count, u32 size);
extern void panel_record_reset_to_lower(SaveDisplayCreateChoiceBoxTaskPayload28 *payload);

SaveDisplayCreateChoiceBoxTaskObject *save_display_create_choice_box_task(void *owner, u16 selector) {
    SaveDisplayCreateChoiceBoxTaskObject *object = task_create_after_parent(owner, save_display_draw_choice_box);

    object->payload_24 = arena_allocate_counted_flagged_list0(1, 0x58);
    object->payload_28 = arena_allocate_counted_flagged_list0(1, 0x6c);
    object->payload_24->field_00 = 0;
    object->payload_28->field_40 = 0;
    object->payload_28->field_54 = selector;

    if (selector == 0) {
        object->payload_28->field_00 = lbl_8034B77C;
        object->payload_28->field_04 = lbl_8034B780;
        object->payload_28->field_0c = lbl_8034B780;
        object->payload_28->field_08 = lbl_8034B784;
        object->payload_28->field_10 = lbl_8034B784;
        object->payload_28->field_4c = save_choice_text_upper;
    } else {
        object->payload_28->field_00 = lbl_8034B788;
        object->payload_28->field_04 = lbl_8034B780;
        object->payload_28->field_0c = lbl_8034B780;
        object->payload_28->field_08 = lbl_8034B78C;
        object->payload_28->field_10 = lbl_8034B78C;
        object->payload_28->field_4c = save_choice_text_lower;
    }

    object->payload_28->field_34 = lbl_8034B6B4;
    panel_record_reset_to_lower(object->payload_28);
    return object;
}
